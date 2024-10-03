#include "clients/odometer.hpp"
#include <cmath>
#include <iostream>
#include <thread>
#ifdef __linux__
#include <fcntl.h>
#include <linux/input.h>
#include <unistd.h>
#endif

Odometer::Odometer(float diameter_in_mm, int pulses_per_revolution) {
    this->diameter_in_mm = diameter_in_mm;
    this->pulses_per_revolution = pulses_per_revolution;
    total_steps_ = 0;
    if (!total_steps_.is_lock_free()) {
        std::cerr << "Odometer total_steps counter is not lock free"
                  << std::endl;
    }
}

void Odometer::run() {
#ifdef __linux__
    const char *devicePath = "/dev/input/event6";
    int fd = open(devicePath, O_RDONLY);
    if (fd == -1) {
        std::cerr << "Failed to open odometer" << std::endl;
        return;
    }

    struct input_event ie;
    std::thread thread([this]() {
        while (true) {
            if (read(fd, &ie, sizeof(struct input_event)) == -1) {
                std::cerr << "Error reading odometer input event" << std::endl;
                break;
            }

            if (ie.type == EV_ABS && ie.code == ABS_X) {
                total_steps = ie.value;
            }
        }
        close(df);
    });
    thread.detach();
#endif
}

void Odometer::mock_run() {
    std::thread thread([this]() {
        while (true) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            total_steps_.fetch_add(pulses_per_revolution / 100);
        }
    });
    thread.detach();
}

int Odometer::total_steps() { return total_steps_.load(); }

float Odometer::total_distance() {
    return total_steps_.load() * M_PI * diameter_in_mm / pulses_per_revolution /
           1000; // in meters
}

float Odometer::distance_since(int total_steps_before) {
    return (total_steps_.load() - total_steps_before) * M_PI * diameter_in_mm /
           pulses_per_revolution / 1000; // in meters
}
