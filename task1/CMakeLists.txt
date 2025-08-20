cmake_minimum_required(VERSION 3.10.0)
project(Task1 VERSION 0.1.0 LANGUAGES C CXX)

find_package(Boost REQUIRED COMPONENTS thread)

add_executable(
    main
    ./src/Task.cpp
    ./src/Server.cpp
    ./src/Cluster.cpp
    ./src/main.cpp
)
target_link_libraries(main PRIVATE Boost::thread)