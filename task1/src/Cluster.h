#pragma once

#include <memory>
#include <queue>
#include <condition_variable>

#include "Server.h"
#include "Task.h"

// There may be unlimited number of tasks
// There is no change of processing tasks loaded yet to a server, even if a higher priority one appears
// If server launches, it won't be forced to disconnect untill !flag_expect_new_tasks_

class Cluster {
public:
    Cluster();
    ~Cluster();
    void allow_max_performance(bool value);
    void add_task(Task task);
    std::string read_task_result(Task::id_t task_id);

private:
    static const int MAX_SERVERS_COUNT_ = 5;
    
    bool flag_expect_new_tasks_ = true;
    bool flag_max_performance_ = false;  // check out set_flag_max_performance
    bool flag_allow_max_performance_ = true;  // for demonstaration purpose
    std::vector<std::shared_ptr<Server>> servers_;  // pointers because objects of Server are immovable
    std::priority_queue<Task> unassigned_tasks_;
    std::unordered_map<Task::id_t, std::string> task_results_;
    std::mutex mtx_tasks_{};
    std::mutex mtx_task_results_{};
    std::condition_variable cv_tasks_;
    std::condition_variable cv_task_results_;
    std::thread connection_handling_thread_;

    void set_flag_max_performance();
    void connect_to_new_server();
    bool are_free_servers_there();
    void handle_connections();
    void place_task_result(Task::id_t task_id, std::string result);
};
