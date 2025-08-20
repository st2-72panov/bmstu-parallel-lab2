#include "Task.h"

#include <iostream>

#include "Random.h"

Task::Task(int priority, Task::id_t id) 
: priority_(priority),
  id_(id),
  do_task([id]() {
    std::this_thread::sleep_for(
        std::chrono::milliseconds(get_random_between(300, 500)));
    std::cout << "Task #" << id << " is done" << std::endl;
    return "some result";
  }) {}

Task::id_t Task::get_id() const { return id_; }

std::string Task::operator()() const { return do_task(); }

bool Task::operator<(const Task& other) const {
    return priority_ < other.priority_;
}
