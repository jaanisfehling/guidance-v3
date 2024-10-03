#include "clients/odometer.hpp"
#include <cmath>
#include <iostream>
#ifdef __linux__
#include <fcntl.h>
#include <linux/input.h>
#include <unistd.h>
#endif

Odometer::Odometer(float diameter_in_mm, int pulses_per_revolution) {
    this->diameter_in_mm = diameter_in_mm;
    this->pulses_per_revolution = pulses_per_revolution;
#ifdef __linux__
    const char *device = "/dev/input/event6";
    fd = open(device, O_RDONLY);
    if (fd == -1) {
        throw std::runtime_error("Failed to open odometer " +
                                 std::string(device));
    }
#endif
}

Odometer::~Odometer() {
#ifdef __linux__
    if (fd != -1) {
        close(fd);
    }
#endif
}

int Odometer::total_steps() {
#ifdef __linux__
    input_event ie;
    // Read events until we get an ABS_X event
    while (read(fd, &ie, sizeof(input_event)) == sizeof(input_event)) {
        if (ie.type == EV_ABS && ie.code == ABS_X) {
            position = ie.value;
            return position;
        }
    }
    return 0;
#else
    return 0;
#endif
}

float Odometer::total_distance() {
    return total_steps() * M_PI * diameter_in_mm / pulses_per_revolution /
           1000; // in meters
}

float Odometer::distance_since(int total_steps_before) {
    return (total_steps() - total_steps_before) * M_PI * diameter_in_mm /
           pulses_per_revolution / 1000; // in meters
}
