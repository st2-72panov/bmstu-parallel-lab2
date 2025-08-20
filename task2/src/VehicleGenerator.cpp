#include "VehicleGenerator.h"

#include <cstdlib>
#include <ctime>
#include <thread>
#include <cassert>

#include "SimulationCfg.h"
#include "Vertex.h"
#include "Vehicle.h"

////////////////////////////////////////////////////////////////////////////////
// public

VehicleGenerator::VehicleGenerator(
    const std::vector<std::shared_ptr<Vertex>>& spawn_list,
    const std::vector<std::shared_ptr<Vertex>>& destination_list) 
: spawn_list_(spawn_list), 
  destination_list_(destination_list) {
    std::srand(time(0));
}

VehicleGenerator::~VehicleGenerator() {
    flag_work_ = false;
    thread_->join();
}

void VehicleGenerator::launch() {
    assert(thread_ == nullptr);
    flag_work_ = true;
    thread_ = std::make_unique<std::thread>(&VehicleGenerator::loop_generate_vehicles, this);
}


////////////////////////////////////////////////////////////////////////////////
// private

void VehicleGenerator::loop_generate_vehicles() {
    int tally = 0;
    while (flag_work_) {
        bool is_emergency_service = rand() % VEHICLES_BEFORE_EMERGENCY == 0;
        int index_A = rand() % spawn_list_.size();
        int index_B;
        do {
            index_B = rand() % destination_list_.size();
        } while (spawn_list_[index_A] == destination_list_[index_B]);

        spawn_list_[index_A]->receive_vehicle(
            std::make_unique<Vehicle>(is_emergency_service, destination_list_[index_B])
        );

        std::this_thread::sleep_for(spawn_period_);
    }
}
