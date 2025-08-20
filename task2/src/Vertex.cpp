#include "Vertex.h"

#include "DirectedEdge.h"
#include "Vehicle.h"

int Vertex::id_counter_ = 0;

Vertex::Vertex(): id(id_counter_++) {
    on_vehicle_receiving = [](std::unique_ptr<Vehicle> vehicle) { /* do nothing */ };
}

bool Vertex::operator==(const Vertex &other) const {
    return id == other.id;
}

bool Vertex::operator!=(const Vertex &other) const {
    return !(*this == other);
}

void Vertex::receive_vehicle(std::unique_ptr<Vehicle> vehicle) {
    if (*vehicle->destination_v != *this) {
        on_vehicle_receiving(std::move(vehicle));
    } else { /* do nothing */ }
}

void Vertex::redefine_on_vehicle_receiving(decltype(on_vehicle_receiving) function) {
    on_vehicle_receiving = function;
}

void Vertex::link_vertices(std::shared_ptr<Vertex> v_start, std::shared_ptr<Vertex> v_end, sim_length_t edge_length) {
    auto edge = std::make_shared<DirectedEdge>(v_start, v_end, edge_length);
    v_start->out_edges.push_back(edge);
    v_end->in_edges.push_back(edge);
}
