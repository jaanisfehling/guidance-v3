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
        double h_dev;

        IMUState();
        // Constructor for target state
        IMUState(IMUState start, double distance, double azimuth, double depth);

        std::string to_json();
        bool is_null();
        void set_tunneled_distance(IMUState start);
        void set_remaining_distance(IMUState target);
        double calculate_target_tunnel_heading(IMUState target);
        void set_horizontal_deviation(IMUState start, double target_tunnel_heading);
};

#endif