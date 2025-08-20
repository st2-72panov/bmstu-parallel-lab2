#pragma once

#include <atomic>
#include <deque>
#include <mutex>
#include <memory>
#include <thread>

#include "SimulationCfg.h"

class DirectedEdge;
class Crossroad;
class Navigator;
class Vehicle;
class QueuedVehicle;

class RoadLane {
public:
    using id_t = int;

    bool flag_after_emergency{false};  // is set by Crossroad. If true, statistics won't be collected at the end of upcoming iteration
    std::binary_semaphore sem_start{0}, sem_finish{0};
    
    RoadLane(id_t id, Crossroad& crossroad, std::shared_ptr<Navigator> navigator);
    ~RoadLane();
    void stop();
    bool is_local_emergency() const;
    
private:
    const double CRITICAL_TRAFFIC_JAM_THRESHOLD_ = 0.85;
    const double TRAFFIC_JAM_THRESHOLD_ = 0.7;
    const double FREE_ROAD_THRESHOLD_ = 0.4;
    const double WORK_DURATION_MULTIPLIER_ = 1.3;
    const sim_time_t INITIAL_WORK_DURATION_ = 10;
    
    const id_t id_;
    bool flag_traffic_jam_{false};
    std::atomic<int> emergency_service_count_{0};
    sim_time_t work_duration_ = INITIAL_WORK_DURATION_;
    Crossroad& crossroad_;
    std::shared_ptr<Navigator> navigator_;
    std::shared_ptr<DirectedEdge> edge_;
    std::deque<std::shared_ptr<QueuedVehicle>> queue_;
    std::mutex mtx_queue_{};
    std::shared_ptr<std::atomic<sim_time_t>> local_time_;
    std::thread thread_;

    void loop_push_vehicles();
    void receive_vehicle(std::unique_ptr<Vehicle> vehicle);
};
