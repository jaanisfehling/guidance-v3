#ifndef ODOMETER_HPP
#define ODOMETER_HPP

#include <atomic>

class Odometer {
    private:
        float diameter_in_mm;
        int pulses_per_revolution;
        std::atomic_int pulses_since_previous_state;
        std::atomic_int pulses_total;

    public:
        Odometer(float diameter_in_mm, int pulses_per_revolution);

        void run();
        void mock_run();

        float state_update(); // Returns distance from previous state in meters
        float total_distance(); // Returns total distance in meters
};

#endif