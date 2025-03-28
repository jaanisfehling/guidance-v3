#include "clients/odometer.hpp"
#include "log.hpp"
#include <cmath>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <linux/input.h>
#include <thread>
#include <unistd.h>

Odometer::Odometer(double diameter_in_mm, int pulses_per_revolution, int steps)
    : diameter_in_mm(diameter_in_mm),
      pulses_per_revolution(pulses_per_revolution), sign(-1), steps(steps),
      fd(-1) {
    std::string device = find_device();
    if (device.empty()) {
        LOG(error) << "Failed to find odometer device";
        return;
    }
    LOG(info) << "Found odometer at " << device;
    fd = open(device.c_str(), O_RDONLY);
    if (fd == -1) {
        LOG(error) << "Failed to open odometer at " << device;
    }
}

Odometer::~Odometer() {
    if (fd != -1) {
        close(fd);
    }
}

std::string Odometer::find_device() {
    DIR *dir;
    struct dirent *ent;
    std::string device_path;

    dir = opendir("/dev/input");
    if (dir != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            if (strncmp(ent->d_name, "event", 5) == 0) {
                std::string full_path =
                    "/dev/input/" + std::string(ent->d_name);
                int fd = open(full_path.c_str(), O_RDONLY);
                if (fd == -1)
                    continue;

#define MAXNAMELEN 256
                char name[MAXNAMELEN] = "Unknown";
                ioctl(fd, EVIOCGNAME(MAXNAMELEN), name);
                close(fd);

                if (strstr(name, "rotary") != NULL) {
                    device_path = full_path;
                    break;
                }
            }
        }
        closedir(dir);
    }
    return device_path;
}

void Odometer::run() {
    if (fd != -1) {
        std::thread thread([this]() {
            struct input_event ie;
            while (true) {
                if (read(fd, &ie, sizeof(input_event)) == sizeof(input_event)) {
                    if (ie.type == EV_REL && ie.code == REL_X) {
                        steps.fetch_add(ie.value);
                    }
                }
            }
        });
        thread.detach();
    }
}

void Odometer::mock_run() {
    std::thread thread([this]() {
        while (true) {
            steps.fetch_add(50);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });
    thread.detach();
}

int Odometer::total_steps() { return sign * steps.load(); }

// distance in m, total steps
std::tuple<double, int> Odometer::total_distance() {
    int steps = total_steps();
    return {steps * M_PI * diameter_in_mm / pulses_per_revolution / 1000,
            steps};
}

// distance since in m, total distance, total steps
std::tuple<double, double, int>
Odometer::distance_since(int total_steps_before) {
    int steps = total_steps();
    return {(steps - total_steps_before) * M_PI * diameter_in_mm /
                pulses_per_revolution / 1000,
            steps * M_PI * diameter_in_mm / pulses_per_revolution / 1000,
            steps};
}

void Odometer::flip_sign() { sign = sign * -1; }

void Odometer::reset() { steps.store(0); }
