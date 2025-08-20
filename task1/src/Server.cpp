#include "Server.h"

#include <iostream>

////////////////////////////////////////////////////////////////////////////////
// public

int Server::id_cnt = 0;

Server::Server(bool& flag_max_performance,
    std::function<void(int, std::string)> place_task_result) 
: id_{id_cnt++},
  flag_max_performance_(flag_max_performance),
  place_task_result(place_task_result) {}

Server::~Server() {
    main_pool_.join();
    if (additional_pool_)
        additional_pool_->join();
}

bool Server::is_overloaded() const {
    return working_main_threads_ == NOMINAL_SERVER_WORKLOAD_;
}

bool Server::can_accept_task() {
    // In real case with real servers this supervisory would be counducted in server's main thread, not in this function
    if (flag_max_performance_ != in_max_performance_mode()) {
        if (flag_max_performance_)
            turn_on_max_performance_mode();
        else if (working_additional_threads_ == 0)
            turn_off_max_performance_mode();
    }

    return working_main_threads_ < NOMINAL_SERVER_WORKLOAD_ || 
        flag_max_performance_ && 
        working_additional_threads_ < MAX_SERVER_WORKLOAD_ - NOMINAL_SERVER_WORKLOAD_;
}

void Server::accept_task(Task task) {
    if (!can_accept_task()) {
        throw std::runtime_error("Task cannot be accepted");
        return;
    }
    
    if (working_main_threads_ < NOMINAL_SERVER_WORKLOAD_) {
        ++working_main_threads_;
        boost::asio::post(
            main_pool_,
            [task = std::move(task), this] {
                auto output = task();
                place_task_result(task.get_id(), output);
                --working_main_threads_;
                render_task_report("normal");
            });
    } else {
        ++working_additional_threads_;
        boost::asio::post(
            *additional_pool_.get(),
            [task = std::move(task), this] {
                auto output = task();
                place_task_result(task.get_id(), output);
                --working_additional_threads_;
                render_task_report("additional");
            });
    }
}

////////////////////////////////////////////////////////////////////////////////
// private

void Server::turn_on_max_performance_mode() {
    additional_pool_ = std::make_unique<boost::asio::thread_pool>(2);
}

void Server::turn_off_max_performance_mode() {
    additional_pool_->stop();
    additional_pool_.reset();
}

bool Server::in_max_performance_mode() const {
    return additional_pool_ != nullptr;
}

void Server::render_task_report(std::string task_type) {
    std::cout << "server_id: " << id_
        << "\t[" << working_main_threads_ << ", " << working_additional_threads_ << ']' 
        << "\t(" << task_type << ")\n"; 
};
