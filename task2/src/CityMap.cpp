#include "CityMap.h"

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <functional>
#include <limits>
#include <map>
#include <queue>

#include "Vertex.h"
#include "DirectedEdge.h"
#include "Crossroad.h"
#include "Navigator.h"

CityMap::CityMap() {
    srand(time(0));

    // generate crossroads
    std::vector<std::vector<std::shared_ptr<Crossroad>>> crossroad_mapping;
    std::map<std::shared_ptr<Crossroad>, std::shared_ptr<std::vector<std::shared_ptr<DirectedEdge>>>> crossroad_edge_map;
    for (int i = 0; i < 3; ++i) {
        const int size = (i == 0) ? 4 : 3;
        crossroad_mapping.emplace_back();
        for (int j = 0; j < size; ++j) {
            auto crossroad_edge_list = std::make_shared<std::vector<std::shared_ptr<DirectedEdge>>>(8, nullptr);
            auto crossroad = std::make_shared<Crossroad>(*this, crossroad_edge_list);
            crossroad_mapping[i].push_back(crossroad);
            crossroad_edge_map[crossroad] = crossroad_edge_list;
        }
    }
    
    // connect crossroads
    for (int row = 0; row < 3; ++row) {
        auto& line = crossroad_mapping[row];
        
        for (int col = 0; col < line.size(); ++col) {
            auto crossroad = line[col]; 

            auto generate_length = [this]() { return MIN_ROAD_LENGTH_ + rand() % (MAX_ROAD_LENGTH_ - MIN_ROAD_LENGTH_); };
            auto connect_crossroad_side_to_other_crossroad = [this, &generate_length, &crossroad_edge_map](
                int start_index,
                std::shared_ptr<Crossroad> cr1,
                std::shared_ptr<Crossroad> cr2
            ) {
                int length = generate_length();

                // a, b - indices of cr1's B-vertices 
                // c, d - indices of cr2's A-vertices
                const int a = start_index;
                const int b = start_index + 1;
                const int c = (b - 4 + 8) % 8;  // there has to be "b", not "a"...
                const int d = (a - 4 + 8) % 8;  // there has to be "a", not "b"...
                // ... because A-vertex indexing differs from B-vertex one

                auto v_start_1 = cr1->b_vertices[a];
                auto v_start_2 = cr1->b_vertices[b];
                auto v_end_1 = cr2->a_vertices[c];
                auto v_end_2 = cr2->a_vertices[d];
                
                Vertex::link_vertices(v_start_1, v_end_1, length);
                Vertex::link_vertices(v_start_2, v_end_2, length);
                crossroad_edge_map[cr2]->at(c) = v_start_1->out_edges[0];
                crossroad_edge_map[cr2]->at(d) = v_start_2->out_edges[0];
                spawn_vertices_.push_back(v_start_1);
                spawn_vertices_.push_back(v_start_2);
                
                for (auto crossroad_ptr_ptr: {&cr1, &cr2})
                    for (auto index: {start_index, start_index + 1})
                        destination_vertices_.push_back((*crossroad_ptr_ptr)->b_vertices[index]);
            };

            auto connect_crossroad_side_to_city_exit = [this, &generate_length, &crossroad_edge_map](
                int start_index,
                std::shared_ptr<Crossroad> crossroad
            ) {
                int length = generate_length();
                for (int index: {start_index, start_index + 1}) {
                    auto v = std::make_shared<Vertex>();
                    Vertex::link_vertices(v, crossroad->a_vertices[index], length);
                    
                    crossroad_edge_map[crossroad]->at(index) = v->out_edges[0];
                    spawn_vertices_.push_back(v);
                    vertex_list_.push_back(v);
                    
                    destination_vertices_.push_back(crossroad->b_vertices[index]);
                }
            };

            // connect north
            if (row > 0)
                connect_crossroad_side_to_other_crossroad(
                    4, crossroad, crossroad_mapping[row - 1][col]);
            else
                connect_crossroad_side_to_city_exit(4, crossroad);
            
            // connect south
            if (row < crossroad_mapping.size() - 1
                && col != crossroad_mapping[0].size() - 1
            )
                connect_crossroad_side_to_other_crossroad(
                    0, crossroad, crossroad_mapping[row + 1][col]);
            else
                connect_crossroad_side_to_city_exit(0, crossroad);

            // connect west
            if (col > 0)
                connect_crossroad_side_to_other_crossroad(
                    2, crossroad, crossroad_mapping[row][col - 1]);
            else
                connect_crossroad_side_to_city_exit(2, crossroad);

            // connect east
            if (col < line.size() - 1)
                connect_crossroad_side_to_other_crossroad(
                    6, crossroad, crossroad_mapping[row][col + 1]);
            else
                connect_crossroad_side_to_city_exit(6, crossroad);
            
            for (int i = 0; i < 8; ++i) {
                vertex_list_.push_back(crossroad->a_vertices[i]);
                vertex_list_.push_back(crossroad->b_vertices[i]);
            }
        }
    }

    // fill crossroad_list
    for (auto& line: crossroad_mapping) {
        for (auto crossroad: line) {
            crossroad_list_.push_back(crossroad);
        }
    }

    navigator = std::make_shared<Navigator>(*this);
}
