#ifndef ODOMETER_HPP
#define ODOMETER_HPP

#include <atomic>
#include <chrono>

class Odometer {
  private:
    float diameter_in_mm;
    int pulses_per_revolution;
    std::atomic_int pulses_since_previous_state;
    std::atomic_int pulses_total;
    std::chrono::steady_clock::time_point last_update;

  public:
    float distance_since_previous_state;
    float speed;

    Odometer(float diameter_in_mm, int pulses_per_revolution);

    void run();
    void mock_run();
    void state_update();    // Returns distance from previous state in meters
    float total_distance(); // Returns total distance in meters
};

#endif