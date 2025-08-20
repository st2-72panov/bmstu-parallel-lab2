#pragma once

#include <map>
#include <memory>
#include <thread>
#include <semaphore>

#include "SimulationCfg.h"

class CityMap;
class Vertex;

class Navigator {
public:
    std::binary_semaphore sem_ready{0};

    Navigator(CityMap& city_map);
    ~Navigator();
    std::shared_ptr<Vertex> find_next_vertex(
        std::shared_ptr<Vertex> current_v,
        std::shared_ptr<Vertex> destination_v) const;

private:
    bool flag_work_{true};
    CityMap& city_map_;
    std::thread thread_;
    std::map<std::shared_ptr<Vertex>,
        std::map<std::shared_ptr<Vertex>, sim_length_t>> quickest_paths_;

    void loop_update_quickest_paths();
};
