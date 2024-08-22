#ifndef ODOMETER_HPP
#define ODOMETER_HPP

class Odometer {
    private:
        float distance_since_previous_state;
        float distance_total;

    public:
        float state_update();
};

#endif