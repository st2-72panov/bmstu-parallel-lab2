#pragma once

#include <functional>
#include <string>

#include <boost/asio/thread_pool.hpp>
#include <boost/asio/post.hpp>

#include "Task.h"

class Server {
public:
    Server(bool& flag_max_performance, 
        std::function<void(int, std::string)> place_task_result);
    ~Server();
    Server(const Server&) = delete;  // because of immovable main_thread_pool
    Server& operator=(const Server&) = delete;
    bool is_overloaded() const;
    bool can_accept_task();
    void accept_task(Task task);

private:
    using id_t = int;

    static const int MAX_SERVER_WORKLOAD_ = 5;
    static const int NOMINAL_SERVER_WORKLOAD_ = 4;
    static id_t id_cnt;
    
    const id_t id_;
    std::atomic<int> working_main_threads_{0};
    std::atomic<int> working_additional_threads_{0};
    const bool& flag_max_performance_;
    boost::asio::thread_pool main_pool_{3};
    std::unique_ptr<boost::asio::thread_pool> additional_pool_;
    const std::function<void(Task::id_t task_id, std::string result)> place_task_result;

    void turn_on_max_performance_mode();
    void turn_off_max_performance_mode();
    bool in_max_performance_mode() const;
    void render_task_report(std::string task_type);;
};