#include "Vehicle.h"

#include "Vertex.h"

Vehicle::Vehicle(
    bool is_emergency_service,
    std::shared_ptr<Vertex> destination_v)
: is_emergency_service(is_emergency_service), 
  destination_v(destination_v) {}
