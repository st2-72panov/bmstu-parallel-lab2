#include <thread>
#include <iostream>

#include "Cluster.h"
#include "Task.h"
#include "Random.h"

int main() {
    std::srand(42);

    Cluster cluster;
    // cluster.allow_max_performance(false);
    for (int i = 1; i <= 50; ++i) {
        Task new_task(get_random_between(1, 3), i);
        cluster.add_task(std::move(new_task));
        
        std::this_thread::sleep_for(
            std::chrono::milliseconds(get_random_between(0, 50)));
    }

    constexpr Task::id_t task_id = 33;
    std::cout << "\nRESULT FROM TASK " << task_id << ": " 
        << cluster.read_task_result(task_id) << '\n' << std::endl;
}
