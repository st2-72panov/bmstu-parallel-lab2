#pragma once

#include <thread>
#include <functional>

class Task {
public:
    using id_t = int;

    Task(int priority, id_t id);
    std::string operator()() const;
    bool operator<(const Task& other) const;
    int get_id() const;

private:
    int priority_;
    id_t id_;
    std::function<std::string()> do_task;
};