#pragma once

#include <vector>
#include <memory>
#include <thread>
#include <chrono>

class Vertex;
class Vehicle;

class VehicleGenerator {
public:
    VehicleGenerator(
        const std::vector<std::shared_ptr<Vertex>>& spawn_list,
        const std::vector<std::shared_ptr<Vertex>>& destination_list);
    ~VehicleGenerator();
    void launch();
private:
    bool flag_work_;
    const std::chrono::milliseconds spawn_period_ = std::chrono::milliseconds(1);
    const std::vector<std::shared_ptr<Vertex>>& spawn_list_;
    const std::vector<std::shared_ptr<Vertex>>& destination_list_;
    std::unique_ptr<std::thread> thread_;
    
    void loop_generate_vehicles();
};
