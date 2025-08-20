#include "SimulationSupervisor.h"

#include "Crossroad.h"
#include "Navigator.h"

SimulationSupervisor::SimulationSupervisor()
: city_map_{std::make_unique<CityMap>()}, 
  vehicle_generator_{std::make_unique<VehicleGenerator>(city_map_->spawn_vertices_, city_map_->destination_vertices_)} {}

void SimulationSupervisor::launch_simulation() {
    city_map_->navigator->sem_ready.acquire();
    for (auto crossroad : city_map_->crossroad_list_)
        crossroad->launch();
    vehicle_generator_->launch();
}
