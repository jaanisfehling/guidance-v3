#ifndef STATE_HPP
#define STATE_HPP

#include <string>

class State {
    public:
        double lat;
        double lon;
        float alt;
        float heading;
        float roll;
        float pitch;
        float speed;

        void Init(double lat, double lon, float alt, float heading, float roll, float pitch, float speed);
        std::string toJSON();
};

#endif