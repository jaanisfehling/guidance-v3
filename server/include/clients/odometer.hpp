#ifndef ODOMETER_HPP
#define ODOMETER_HPP

#include <atomic>
#include <string>
#include <tuple>

class Odometer {
  private:
    float diameter_in_mm;
    int pulses_per_revolution;
    int fd;
    std::atomic<int> steps = 0;

    int total_steps();
#ifdef __linux__
    static char *find_device();
#endif

  public:
    Odometer(float diameter_in_mm, int pulses_per_revolution);
    ~Odometer();

    void run();
    void mock_run();
    std::tuple<float, int> total_distance(); // distance in m, total steps
    std::tuple<float, float, int>
    distance_since(int total_steps_before); // distance since in m, total
                                            // distance, total steps
};

#endif