#include "RoadLane.h"

#include <cassert>
#include <chrono>
#include <thread>
#include <algorithm>

#include "Vertex.h"
#include "DirectedEdge.h"
#include "Vehicle.h"
#include "QueuedVehicle.h"
#include "Crossroad.h"
#include "Navigator.h"

////////////////////////////////////////////////////////////////////////////////
// public

RoadLane::RoadLane(id_t id, Crossroad& crossroad, std::shared_ptr<Navigator> navigator)
: id_(id),
  crossroad_(crossroad),
  navigator_{navigator},
  edge_(crossroad_.edge_list_->at(id_)),
  thread_([this]() { loop_push_vehicles(); }){
    local_time_ = std::make_shared<std::atomic<sim_time_t>>(0);
    edge_->v_start->redefine_on_vehicle_receiving(
        [this](std::unique_ptr<Vehicle> vehicle) { receive_vehicle(std::move(vehicle)); });
}

RoadLane::~RoadLane() {
    thread_.join();
}

void RoadLane::stop() {
    assert(!crossroad_.flag_work_);
    sem_start.release();
}

bool RoadLane::is_local_emergency() const {
    return flag_traffic_jam_ || emergency_service_count_.load() > 0;
}

////////////////////////////////////////////////////////////////////////////////
// private

void RoadLane::loop_push_vehicles() {
    auto get_queue_size = [this]() {
        mtx_queue_.lock();
        auto size = queue_.size();
        mtx_queue_.unlock();
        return size;
    };

    sem_start.acquire();
    while (crossroad_.flag_work_) {
        if (crossroad_.global_time_ != nullptr)
            local_time_->store(crossroad_.global_time_->load());
        crossroad_.update_global_time(local_time_);

        // simulate passed time
        {
            sim_length_t current_limit = edge_->length;
            int queue_size = get_queue_size();
            for (int i = 0; i < queue_size; ++i) {
                mtx_queue_.lock();
                auto vehicle = queue_[i];
                mtx_queue_.unlock();
                sim_length_t new_position = std::min(
                    current_limit,
                    vehicle->passed + local_time_->load() - vehicle->check_time 
                );
                vehicle->passed = new_position;
                current_limit = new_position - 1;
            }
        }

        // enlarge working time in case of a jam
        if (get_queue_size() / edge_->length > TRAFFIC_JAM_THRESHOLD_)
            work_duration_ *= WORK_DURATION_MULTIPLIER_;

        // simulate active time
        sim_time_t total_waiting_time = 0;
        int vehicle_tally = 0;
        for (int i = work_duration_; i > 0 || is_local_emergency(); --i) {
            auto start_timestamp = std::chrono::high_resolution_clock::now();
            
            if (crossroad_.signal_global_emergency_ && !is_local_emergency() || !crossroad_.flag_work_)
                goto red_light;

            local_time_->fetch_add(1);
            mtx_queue_.lock();
            if (!queue_.empty() && queue_.front()->passed == edge_->length) {
                auto front_vehicle = queue_.front();
                queue_.pop_front();
                
                if (is_local_emergency()) {
                    if (front_vehicle->vehicle->is_emergency_service)
                        emergency_service_count_.fetch_add(-1);
                    if (flag_traffic_jam_ && queue_.size() / edge_->length <= FREE_ROAD_THRESHOLD_)
                        flag_traffic_jam_ = false;
                    if (!is_local_emergency())
                        crossroad_.dismiss_emergency();
                }

                front_vehicle->next_vertex->receive_vehicle(front_vehicle->extract_vehicle());
                total_waiting_time += local_time_->load() - front_vehicle->queueEntryTime;
                ++vehicle_tally;
            }
            for (auto vehicle: queue_)
                vehicle->drive_for(1);
            mtx_queue_.unlock();
            
            auto end_timestamp = std::chrono::high_resolution_clock::now();
            auto delta = SIM_TICK_DURATION - (end_timestamp - start_timestamp);
            if (delta > std::chrono::nanoseconds(0))
                std::this_thread::sleep_for(delta);
        }

        if (!flag_after_emergency)
            edge_->avg_waiting_time = (vehicle_tally == 0) ? 0 : total_waiting_time / vehicle_tally;
        else
            flag_after_emergency = false;

red_light:
        sem_finish.release();
        sem_start.acquire();
    }
}

void RoadLane::receive_vehicle(std::unique_ptr<Vehicle> vehicle) {
    auto next_vertex = navigator_->find_next_vertex(
        edge_->v_end, 
        vehicle->destination_v);
    const bool& is_emergency_service = vehicle->is_emergency_service;

    mtx_queue_.lock();
    sim_time_t time = (crossroad_.global_time_ == nullptr) ? 0 : crossroad_.global_time_->load();
    std::shared_ptr<QueuedVehicle> queued_vehicle = std::make_shared<QueuedVehicle>(
        time,
        next_vertex,
        local_time_,
        std::move(vehicle));
    queue_.emplace_back(queued_vehicle);
    int size = queue_.size();
    mtx_queue_.unlock();

    if (is_emergency_service)
        emergency_service_count_.fetch_add(1);
    else if (size > CRITICAL_TRAFFIC_JAM_THRESHOLD_ * edge_->length)
        flag_traffic_jam_ = true;
    else return;
    crossroad_.on_emergency(id_);
}
