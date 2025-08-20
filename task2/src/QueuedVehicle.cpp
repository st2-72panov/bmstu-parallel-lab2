#include "QueuedVehicle.h"

#include "Vertex.h"
#include "Vehicle.h"

QueuedVehicle::QueuedVehicle(
    const sim_time_t queueEntryTime,
    const std::shared_ptr<Vertex> next_vertex,
    const std::shared_ptr<std::atomic<sim_time_t>> local_time,
    std::unique_ptr<Vehicle> vehicle)
: vehicle(std::move(vehicle)),
  queueEntryTime(queueEntryTime),
  next_vertex(next_vertex),
  local_time(local_time),
  passed(0),
  check_time(queueEntryTime) {}

void QueuedVehicle::drive_for(sim_time_t duration) {
    passed += duration;
    check_time = local_time->load();
}

std::unique_ptr<Vehicle> QueuedVehicle::extract_vehicle() {
    return std::move(vehicle);
}
