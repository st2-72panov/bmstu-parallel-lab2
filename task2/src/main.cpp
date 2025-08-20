#include <iostream>
#include <string>

#include "SimulationSupervisor.h"

int main() {
    SimulationSupervisor supervisor{};
    supervisor.launch_simulation();
    
    // program runs until input
    std::cout << "Input something to quit simulation" << std::endl;
    std::cout << "> ";
    std::string s;
    std::cin >> s;
}
