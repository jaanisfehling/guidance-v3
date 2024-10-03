#ifndef ODOMETER_HPP
#define ODOMETER_HPP

#include <atomic>
#include <chrono>

class Odometer {
  private:
    float diameter_in_mm;
    int pulses_per_revolution;
    std::atomic<int> total_steps_;

  public:
    Odometer(float diameter_in_mm, int pulses_per_revolution);

    void run();
    void mock_run();
    int total_steps();
    float total_distance();                       // in m
    float distance_since(int total_steps_before); // in m
};

#endif