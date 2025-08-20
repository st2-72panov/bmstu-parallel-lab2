#pragma once

#include <memory>

#include "SimulationCfg.h"

class Vertex;

struct Vehicle {
    const bool is_emergency_service = false;
    const std::shared_ptr<Vertex> destination_v;
    
    Vehicle(
        bool is_emergency_service,
        std::shared_ptr<Vertex> destination_v
    );
};
