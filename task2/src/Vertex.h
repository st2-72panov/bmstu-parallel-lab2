#pragma once

#include <vector>
#include <memory>
#include <functional>

#include "SimulationCfg.h"

class DirectedEdge;
class Vehicle;

class Vertex {
private:
    static int id_counter_;
    std::function<void(std::unique_ptr<Vehicle>)> on_vehicle_receiving;

public:
    const int id;
    std::vector<std::shared_ptr<DirectedEdge>> in_edges, out_edges;

    Vertex();
    bool operator==(const Vertex &other) const;
    bool operator!=(const Vertex &other) const;
    void receive_vehicle(std::unique_ptr<Vehicle> vehicle);
    void redefine_on_vehicle_receiving(decltype(on_vehicle_receiving) function);
    static void link_vertices(std::shared_ptr<Vertex> v_start, std::shared_ptr<Vertex> v_end, sim_length_t edge_length);
};
