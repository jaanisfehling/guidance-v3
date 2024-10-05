#include "clients/odometer.hpp"
#include <cmath>
#include <iostream>
#ifdef __linux__
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <linux/input.h>
#include <unistd.h>
#endif
#include <thread>

Odometer::Odometer(float diameter_in_mm, int pulses_per_revolution) {
    this->diameter_in_mm = diameter_in_mm;
    this->pulses_per_revolution = pulses_per_revolution;
#ifdef __linux__
    const char *device = find_device();
    if (device == NULL) {
        std::cerr << "Failed to find odometer device" << std::endl;
        return;
    }
    std::cout << "Found odometer at " << device << std::endl;
    fd = open(device, O_RDONLY);
    if (fd == -1) {
        std::cerr << "Failed to open odometer at " << device << std::endl;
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

#ifdef __linux__
char *Odometer::find_device() {
    DIR *dir;
    struct dirent *ent;
    static char devicePath[256]; // Static to ensure it remains valid after
                                 // function returns
    dir = opendir("/dev/input");
    if (dir != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            if (strncmp(ent->d_name, "event", 5) == 0) {
                snprintf(devicePath, sizeof(devicePath), "/dev/input/%s",
                         ent->d_name);
                int fd = open(devicePath, O_RDONLY);
                if (fd == -1)
                    continue;

                char name[256] = "Unknown";
                ioctl(fd, EVIOCGNAME(sizeof(name)), name);
                close(fd);

                if (strstr(name, "rotary") != NULL) {
                    closedir(dir);
                    return devicePath;
                }
            }
        }
        closedir(dir);
    }
    return NULL;
}
#endif

void Odometer::run() {
#ifdef __linux__
    std::thread thread([this]() {
        struct input_event ie;
        while (true) {
            if (read(fd, &ie, sizeof(input_event)) == sizeof(input_event)) {
                if (ie.type == EV_ABS && ie.code == ABS_X) {
                    steps.store(ie.value);
                }
            }
        }
    });
    thread.detach();
#endif
}

void Odometer::mock_run() {
    std::thread thread([this]() {
        while (true) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            steps.fetch_add(pulses_per_revolution / 100);
        }
    });
    thread.detach();
}

int Odometer::total_steps() { return steps.load(); }

std::tuple<float, int> Odometer::total_distance() {
    int steps = total_steps();
    return {steps * M_PI * diameter_in_mm / pulses_per_revolution / 1000,
            steps};
}

std::tuple<float, float, int> Odometer::distance_since(int total_steps_before) {
    int steps = total_steps();
    return {(steps - total_steps_before) * M_PI * diameter_in_mm /
                pulses_per_revolution / 1000,
            steps * M_PI * diameter_in_mm / pulses_per_revolution / 1000,
            steps};
}
