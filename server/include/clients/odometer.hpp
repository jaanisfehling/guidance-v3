#ifndef ODOMETER_HPP
#define ODOMETER_HPP

#include <atomic>
#include <string>
#include <tuple>

class Odometer {
  public:
    Odometer(float diameter_in_mm, int pulses_per_revolution);
    ~Odometer();

    void run();
    void mock_run();
    int total_steps();
    std::tuple<float, int> total_distance(); // distance in m, total steps
    std::tuple<float, float, int>
    distance_since(int total_steps_before); // distance since in m, total
                                            // distance, total steps
    float diameter_in_mm;
    int pulses_per_revolution;

  private:
    int fd;
    std::atomic<int> steps;

#ifdef __linux__
    std::string find_device();
#endif
};

#endif