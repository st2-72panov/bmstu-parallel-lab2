#pragma once

#include <vector>
#include <memory>

#include "SimulationCfg.h"

class Vertex;
class Navigator;
class Crossroad;
class SimulationSupervisor;

class CityMap {
    friend class SimulationSupervisor;
    friend class Navigator;
public:
    CityMap();
    std::shared_ptr<Navigator> navigator{nullptr};
private:
    const int MAX_ROAD_LENGTH_ = 50;
    const int MIN_ROAD_LENGTH_ = 20;
    
    std::vector<std::shared_ptr<Vertex>> vertex_list_;
    std::vector<std::shared_ptr<Crossroad>> crossroad_list_;
    std::vector<std::shared_ptr<Vertex>> spawn_vertices_;
    std::vector<std::shared_ptr<Vertex>> destination_vertices_;
};
