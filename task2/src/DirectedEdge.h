#pragma once

#include <memory>

#include "SimulationCfg.h"

class Vertex;

struct DirectedEdge {
    const std::shared_ptr<Vertex> v_start, v_end;
    const sim_length_t length;
    sim_time_t avg_waiting_time{0};

    DirectedEdge(
        const std::shared_ptr<Vertex> v_start,
        const std::shared_ptr<Vertex> v_end,
        const sim_length_t length);
    sim_length_t get_effective_length() const;
};
