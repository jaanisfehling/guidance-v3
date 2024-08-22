#include "odometer.hpp"

float
Odometer::state_update() {
    distance_total += distance_since_previous_state;
    float tmp = distance_since_previous_state;
    distance_since_previous_state = 0.0;
    return tmp;
}