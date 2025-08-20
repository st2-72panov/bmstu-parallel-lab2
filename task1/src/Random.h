#pragma once

#include <random>

inline int get_random_between(int min, int max) {
    return min + std::rand() % (max - min + 1);
}