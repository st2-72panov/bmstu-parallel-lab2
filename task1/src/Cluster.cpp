#include "Cluster.h"

#include <iostream>

////////////////////////////////////////////////////////////////////////////////
// public

Cluster::Cluster() : connection_handling_thread_(&Cluster::handle_connections, this) {
    servers_.reserve(MAX_SERVERS_COUNT_);
    connect_to_new_server();
}

Cluster::~Cluster() {
    flag_expect_new_tasks_ = false;
    cv_tasks_.notify_one();
    if (connection_handling_thread_.joinable())
        connection_handling_thread_.join();
}

void Cluster::allow_max_performance(bool value) {
    flag_allow_max_performance_ = value;
}


void Cluster::add_task(Task task) {
    std::unique_lock<std::mutex> lock(mtx_tasks_);
    unassigned_tasks_.emplace(std::move(task));
    lock.unlock();
    cv_tasks_.notify_one();
}

std::string Cluster::read_task_result(Task::id_t task_id) {
    std::unique_lock<std::mutex> lock(mtx_task_results_);
    cv_task_results_.wait(lock, [&task_id, this] { 
        return task_results_.find(task_id) != task_results_.end(); });
    auto node = task_results_.extract(task_id);
    lock.unlock();
    return std::move(node.mapped());
}

////////////////////////////////////////////////////////////////////////////////
// private

void Cluster::set_flag_max_performance() {
    if (flag_allow_max_performance_)
        flag_max_performance_ = true;
}

void Cluster::connect_to_new_server() {
    servers_.push_back(std::make_shared<Server>(
        std::ref(flag_max_performance_), 
        [this](Task::id_t task_id, std::string result) {
            place_task_result(task_id, std::move(result)); 
        }));
    std::cout << "-- new server --\n";
}

bool Cluster::are_free_servers_there() {
    for (const auto& server_ptr: servers_)
        if (!server_ptr->is_overloaded())
            return true;
    return false;
}

void Cluster::handle_connections() {
    std::unique_lock<std::mutex> lock(mtx_tasks_, std::defer_lock);
    while (flag_expect_new_tasks_ || !unassigned_tasks_.empty()) {
        lock.lock();
        if (unassigned_tasks_.empty() && flag_expect_new_tasks_) {
            flag_max_performance_ = false;
            cv_tasks_.wait(lock, [this] { 
                return !unassigned_tasks_.empty() || !flag_expect_new_tasks_;
            });
        }

        for (const auto& server_ptr: servers_)
            while (!unassigned_tasks_.empty() && server_ptr->can_accept_task()) {
                auto new_task = std::move(unassigned_tasks_.top());
                unassigned_tasks_.pop();
                server_ptr->accept_task(std::move(new_task));
            }
        lock.unlock();

        if (!are_free_servers_there()) {
            if (servers_.size() == MAX_SERVERS_COUNT_)
                set_flag_max_performance();
            else
                connect_to_new_server();
        }
    }
}

void Cluster::place_task_result(Task::id_t task_id, std::string result) {
    std::lock_guard<std::mutex> lock(mtx_task_results_);
    task_results_[task_id] = result;
}
