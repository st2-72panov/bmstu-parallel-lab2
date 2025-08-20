#include <atomic>
#include <cassert>

#include "Vertex.h"
#include "DirectedEdge.h"
#include "RoadLane.h"
#include "Crossroad.h"
#include "CityMap.h"

////////////////////////////////////////////////////////////////////////////////
// public

Crossroad::Crossroad(CityMap& city_map, std::shared_ptr<std::vector<std::shared_ptr<DirectedEdge>>> edge_list)
: city_map_(city_map), edge_list_(edge_list) {
    // create vertices
    for (int i = 0; i < 8; ++i) {
        a_vertices.push_back(std::make_shared<Vertex>());
        b_vertices.push_back(std::make_shared<Vertex>());
    }

    // link A-vertices with B-vertices
    auto get_start_point = [](int i) { 
        return (i % 2 == 0) ? (4 + i) : (2 + i);
    };
    for (int a = 0; a < 8; ++a)
        for (int j = 2 * 2, b = get_start_point(a) % 8;    j;    --j, b = (b + 1) % 8)
            Vertex::link_vertices(a_vertices[a], b_vertices[b], 1);
}

Crossroad::~Crossroad() {
    terminate();
    if (thread_->joinable())
        thread_->join();
}

void Crossroad::launch() {
    assert(road_lane_list_.empty());
    for (int i = 0; i < 8; ++i) {
        auto new_road_lane = std::make_shared<RoadLane>(i, std::ref(*this), city_map_.navigator);
        road_lane_list_.push_back(std::move(new_road_lane));
    }
    
    assert(thread_ == nullptr);
    flag_work_ = true;
    thread_ = std::make_unique<std::thread>(&Crossroad::loop_do_work, this);
}


////////////////////////////////////////////////////////////////////////////////
// private

void Crossroad::loop_do_work() {
    while (flag_work_) {
        mtx_emergency_.lock();
        if (!emergency_queue_.empty()) {
            auto road_lane_id = emergency_queue_.front();
            emergency_queue_.pop_front();

            for (auto road_lane: road_lane_list_)
                road_lane->flag_after_emergency = true;
            mode_ = road_lane_id % 4;
        }
        mtx_emergency_.unlock();

        const auto& active_road_lane_ids = TRAFFIC_LIGHTS_ORDER_LIST_[mode_];
        for (const int& id: active_road_lane_ids)
            road_lane_list_[id]->sem_start.release();
        for (const int& id: active_road_lane_ids)
            road_lane_list_[id]->sem_finish.acquire();
        
        mode_ = (mode_ + 1) % 4;
    }

    terminate();
}

void Crossroad::update_global_time(std::shared_ptr<std::atomic<sim_time_t>> local_time) {
    static std::atomic<int> pass = 0;
    if (pass.fetch_add(1) == TRAFFIC_LIGHTS_ORDER_LIST_[mode_].size()) {
        global_time_ = local_time;
        pass.store(0);
    }
}

void Crossroad::on_emergency(int road_lane_id) {
    mtx_emergency_.lock();
    signal_global_emergency_ = true;
    emergency_queue_.push_back(road_lane_id);
    mtx_emergency_.unlock();
}

void Crossroad::dismiss_emergency() {
    mtx_emergency_.lock();
    if (emergency_queue_.empty())
        signal_global_emergency_ = false;
    mtx_emergency_.unlock();
}

void Crossroad::terminate() {
    flag_work_ = false;
    for (auto road_lane: road_lane_list_)
        road_lane->stop();
}
