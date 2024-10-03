#ifndef ODOMETER_HPP
#define ODOMETER_HPP

#include <tuple>

class Odometer {
  private:
    float diameter_in_mm;
    int pulses_per_revolution;
    int fd;

    int total_steps();

  public:
    Odometer(float diameter_in_mm, int pulses_per_revolution);
    ~Odometer();

    std::tuple<float, int> total_distance(); // distance in m, total steps
    std::tuple<float, float, int>
    distance_since(int total_steps_before); // distance since n m, total
                                            // distance, total steps
};

#endif