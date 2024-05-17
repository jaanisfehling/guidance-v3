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
        double distance;
        double distance_remaining;

        std::string toJSON();
        bool isNull();
        void setTunneledDistance(IMUState start);
        void setRemainingDistance(IMUState target);
};

#endif