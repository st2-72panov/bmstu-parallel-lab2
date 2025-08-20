#pragma once
#include <chrono>

using sim_length_t = int;
using sim_time_t = int;

const auto SIM_TICK_DURATION = std::chrono::milliseconds(100);
const auto SIM_VEHICLE_SPAWN_PERIOD = SIM_TICK_DURATION / 5;
const auto SIM_MAP_UPDATING_PERIOD = SIM_TICK_DURATION * 20;
const int VEHICLES_BEFORE_UPDATING_MAP = 500;
const int VEHICLES_BEFORE_EMERGENCY = 5000;
