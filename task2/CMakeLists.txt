cmake_minimum_required(VERSION 3.10.0)
project(Task2 VERSION 0.1.0 LANGUAGES C CXX)

add_executable(
    Task2
    ./src/Crossroad.cpp
    ./src/DirectedEdge.cpp
    ./src/QueuedVehicle.cpp 
    ./src/RoadLane.cpp 
    ./src/CityMap.cpp 
    ./src/Navigator.cpp
    ./src/SimulationSupervisor.cpp 
    ./src/Vehicle.cpp 
    ./src/VehicleGenerator.cpp 
    ./src/Vertex.cpp 
    ./src/main.cpp
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++20")