#ifndef ODOMETER_HPP
#define ODOMETER_HPP

#include <atomic>
#include <string>
#include <tuple>

class Odometer {
  public:
    double diameter_in_mm;
    int pulses_per_revolution;

    Odometer(double diameter_in_mm, int pulses_per_revolution);
    ~Odometer();

    void run();
    void mock_run();
    void flip_sign();
    int total_steps();
    std::tuple<double, int> total_distance(); // distance in m, total steps
    std::tuple<double, double, int>
    distance_since(int total_steps_before); // distance since in m, total
                                            // distance, total steps

  private:
    int fd;
    int sign; // the odometer makes pos/neg steps to move forward
    std::atomic<int> steps;

    std::string find_device();
};

#endif