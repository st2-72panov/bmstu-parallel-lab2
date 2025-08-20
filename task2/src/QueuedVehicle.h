#pragma once

#include <atomic>
#include <memory>

#include "SimulationCfg.h"

class Vertex;
class Vehicle;

struct QueuedVehicle {
    std::unique_ptr<Vehicle> vehicle;
    const sim_time_t queueEntryTime;
    const std::shared_ptr<Vertex> next_vertex;
    const std::shared_ptr<std::atomic<sim_time_t>> local_time;
    sim_length_t passed;
    sim_time_t check_time;

    QueuedVehicle(
        const sim_time_t queueEntryTime,
        const std::shared_ptr<Vertex> next_vertex,
        const std::shared_ptr<std::atomic<sim_time_t>> local_time,
        std::unique_ptr<Vehicle> vehicle
    );
    void drive_for(sim_time_t time);
    std::unique_ptr<Vehicle> extract_vehicle();
};
