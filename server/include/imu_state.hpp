#ifndef IMU_STATE_HPP
#define IMU_STATE_HPP

#include <string>

class IMUState {
    public:
        double lat;
        double lon;
        float alt;
        float heading;
        float roll;
        float pitch;
        float speed;
        float distance;
        float distance_remaining;

        std::string toJSON();
        bool isNull();
};

#endif