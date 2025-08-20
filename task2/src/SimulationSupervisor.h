#pragma once
#include <memory>

#include "CityMap.h"
#include "VehicleGenerator.h"

class SimulationSupervisor {
public:
    SimulationSupervisor();
    void launch_simulation();
private:
    std::unique_ptr<CityMap> city_map_;
    std::unique_ptr<VehicleGenerator> vehicle_generator_;
};
