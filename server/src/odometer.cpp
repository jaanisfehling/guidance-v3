#include "odometer.hpp"
#include <chrono>
#include <cmath>
#include <thread>

Odometer::Odometer(float diameter_in_mm, int pulses_per_revolution) {
    this->diameter_in_mm = diameter_in_mm;
    this->pulses_per_revolution = pulses_per_revolution;
    pulses_since_previous_state = 0;
    pulses_total = 0;
}

void Odometer::run() {}

void Odometer::mock_run() {
    std::thread thread([this]() {
        while (true) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            pulses_since_previous_state.fetch_add(pulses_per_revolution / 100);
        }
    });
    thread.detach();
}

float Odometer::state_update() {
    int tmp = pulses_since_previous_state.load();
    pulses_since_previous_state = 0;
    pulses_total.fetch_add(tmp);
    return tmp * M_PI * diameter_in_mm / pulses_per_revolution /
           1000; // in meters
}

float Odometer::total_distance() {
    return pulses_total.load() * M_PI * diameter_in_mm / pulses_per_revolution /
           1000; // in meters
}