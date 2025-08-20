#include "DirectedEdge.h"
#include "Vertex.h"

DirectedEdge::DirectedEdge(
    const std::shared_ptr<Vertex> v_start,
    const std::shared_ptr<Vertex> v_end,
    const sim_length_t length)
: v_start(v_start), v_end(v_end), length(length) {}

sim_length_t DirectedEdge::get_effective_length() const {
    return length + avg_waiting_time * 1;
}
