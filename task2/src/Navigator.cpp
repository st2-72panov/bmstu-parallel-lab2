#include "Navigator.h"

#include <queue>
#include <limits>
#include <cassert>
#include <algorithm>
#include <thread>

#include "Vertex.h"
#include "DirectedEdge.h"
#include "CityMap.h"

////////////////////////////////////////////////////////////////////////////////
// public

Navigator::Navigator(CityMap& city_map)
: city_map_(city_map), thread_(&Navigator::loop_update_quickest_paths, std::ref(*this)) {}

Navigator::~Navigator() {
    flag_work_ = false;
    thread_.join();
}

std::shared_ptr<Vertex> Navigator::find_next_vertex(
    std::shared_ptr<Vertex> current_v,
    std::shared_ptr<Vertex> destination_v
) const {
    auto distances = quickest_paths_.at(destination_v);
    assert(!distances.empty());
    
    auto in_vertex_reach = [&current_v](const std::shared_ptr<Vertex>& other) -> bool {
        auto& out_edges = current_v->out_edges;
        auto found = std::find_if(
            out_edges.begin(),
            out_edges.end(),
            [&other](std::shared_ptr<DirectedEdge> edge) -> bool {
                return other == edge->v_end;
            }
        );
        return found != out_edges.end();
    };

    return std::min_element(
        distances.begin(),
        distances.end(),
        [&in_vertex_reach](
            const std::pair<std::shared_ptr<Vertex>, sim_length_t>& a, 
            const std::pair<std::shared_ptr<Vertex>, sim_length_t>& b) 
        -> bool {
            return !in_vertex_reach(b.first) || in_vertex_reach(a.first) && a.second < b.second;
        }
    )->first;
}

////////////////////////////////////////////////////////////////////////////////
// private

void Navigator::loop_update_quickest_paths() {
    while (flag_work_) {
        std::map<std::shared_ptr<Vertex>, std::map<std::shared_ptr<Vertex>, sim_length_t>> new_quickest_paths;
        // using Dijkstra's algorithm
        for (auto main_v: city_map_.vertex_list_) {
            std::map<std::shared_ptr<Vertex>, sim_length_t> distances;
            for (auto v: city_map_.vertex_list_)
                distances[v] = (v == main_v) 
                    ? 0 : std::numeric_limits<sim_length_t>::max();

            auto min_heap_cmp = [](const auto& a, const auto& b) {
                return a.first > b.first;
            };
            using QueueElement = std::pair<sim_length_t, std::shared_ptr<Vertex>>;
            std::priority_queue<QueueElement, std::vector<QueueElement>, decltype(min_heap_cmp)> not_approved_heap(min_heap_cmp);
            not_approved_heap.push({0, main_v});

            /* When we update neighbor's distances ["1)"], multiple pairs of same Vertex occure in heap. 
            But incorrect ones are just deleted and ignored when we come accross them ["2)"]*/
            while (!not_approved_heap.empty()) {
                auto [current_dist, current_v] = not_approved_heap.top();
                not_approved_heap.pop();
                if (current_dist != distances[current_v])  // 2)
                    continue;

                for (auto edge : current_v->in_edges) {
                    auto neighbor = edge->v_start;
                    sim_length_t new_dist = current_dist + edge->get_effective_length();
                    if (new_dist < distances[neighbor]) {  // 1)
                        distances[neighbor] = new_dist;
                        not_approved_heap.push({new_dist, neighbor});
                    }
                }
            }
            new_quickest_paths.emplace(std::make_pair(main_v, std::move(distances)));
        }
        quickest_paths_ = std::move(new_quickest_paths);

        sem_ready.release();
        std::this_thread::sleep_for(SIM_MAP_UPDATING_PERIOD);
    }
}
