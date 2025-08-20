#pragma once

#include <vector>
#include <deque>
#include <memory>
#include <atomic>
#include <thread>

#include "SimulationCfg.h"

class Vertex;
class DirectedEdge;
class RoadLane;
class CityMap;

class Crossroad {
    friend class RoadLane;
public:
    std::vector<std::shared_ptr<Vertex>> a_vertices;
    std::vector<std::shared_ptr<Vertex>> b_vertices;

    Crossroad(CityMap& city_map, std::shared_ptr<std::vector<std::shared_ptr<DirectedEdge>>> edge_list);
    ~Crossroad();
    void create_road_lanes();
    void launch();

private:
    const std::vector<std::vector<int>> TRAFFIC_LIGHTS_ORDER_LIST_ = {{0, 4}, {1, 5}, {2, 6}, {3, 7}};
    
    bool flag_work_{false};
    bool signal_global_emergency_{false};
    int mode_ = 0;
    CityMap& city_map_;
    std::vector<std::shared_ptr<RoadLane>> road_lane_list_;
    std::shared_ptr<std::vector<std::shared_ptr<DirectedEdge>>> edge_list_;
    std::deque<int> emergency_queue_;
    std::mutex mtx_emergency_{};
    std::shared_ptr<std::atomic<sim_time_t>> global_time_;
    std::unique_ptr<std::thread> thread_ = nullptr;

    void loop_do_work();
    void update_global_time(std::shared_ptr<std::atomic<sim_time_t>> local_time);
    void on_emergency(int road_lane_id);
    void dismiss_emergency();
    void terminate();
};
