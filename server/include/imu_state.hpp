#ifndef IMU_STATE_HPP
#define IMU_STATE_HPP

#include <boost/json.hpp>
#include <string>

using namespace boost::json;

class IMUState {
  public:
    double lat;
    double lon;
    float alt;
    float heading; // 0 - 360
    float roll;    // -180 - 180
    float pitch;   // -90 - 90
    float ins_speed;
    double ins_distance;
    double ins_distance_remaining;
    double ins_h_dev;
    // Dead reckoning/AHRS mode
    float ahrs_x;
    float ahrs_y;
    float ahrs_z;
    float ahrs_h_dev;
    float ahrs_speed;
    float odometer_distance;
    float ahrs_surface_distance;
    // Status info
    float heading_std_dev;

    IMUState();
    IMUState(double lat, double lon, float alt, float heading, float roll,
             float pitch, float speed, float heading_std_dev);
    // Constructor for target state
    IMUState(IMUState &start, double distance, double azimuth, double depth);

    bool is_null();
    void set_tunneled_distance(IMUState &start);
    void set_remaining_distance(IMUState &target);
    double calculate_target_tunnel_heading(IMUState &target);
    void set_horizontal_deviation(IMUState &prev, double prev_optimal_heading);
    void dead_reckoning(IMUState &previous,
                        float distance_since_previous_state);
    void set_ahrs_horizontal_deviation(IMUState &start, IMUState &target);
    static float to_0_360_range(float degrees);
    static float to_radians(float degrees);
};

namespace boost {
namespace json {

template <typename value>
void tag_invoke(const value_from_tag &, value &jv, IMUState const &state) {
    object json;
    json["lat"] = state.lat;
    json["lon"] = state.lon;
    json["alt"] = state.alt;
    json["heading"] = state.heading;
    json["roll"] = state.roll;
    json["pitch"] = state.pitch;
    json["ins_speed"] = state.speed;
    json["ins_distance"] = state.distance;
    json["ins_distance_remaining"] = state.distance_remaining;
    json["ins_h_dev"] = state.h_dev;
    json["ahrs_x"] = state.ahrs_x;
    json["ahrs_y"] = state.ahrs_y;
    json["ahrs_z"] = state.ahrs_z;
    json["ahrs_h_dev"] = state.ahrs_h_dev;
    json["ahrs_speed"] = state.ahrs_speed;
    json["odometer_distance"] = state.odometer_distance;
    json["ahrs_surface_distance"] = state.ahrs_surface_distance;
    json["heading_std_dev"] = state.heading_std_dev;
    jv = json;
}

template <typename value>
IMUState tag_invoke(const value_to_tag<IMUState> &, value const &jv) {
    object const &obj = jv.as_object();
    IMUState state = IMUState(
        obj.at("lat").is_null() ? 0.0 : obj.at("lat").as_double(),
        obj.at("lon").is_null() ? 0.0 : obj.at("lon").as_double(),
        obj.at("alt").is_null() ? 0.0 : obj.at("alt").as_double(),
        obj.at("heading").is_null() ? 0.0 : obj.at("heading").as_double(),
        obj.at("roll").is_null() ? 0.0 : obj.at("roll").as_double(),
        obj.at("pitch").is_null() ? 0.0 : obj.at("pitch").as_double(),
        obj.at("speed").is_null() ? 0.0 : obj.at("speed").as_double(),
        obj.at("heading_std_dev").is_null()
            ? 0.0
            : obj.at("heading_std_dev").as_double());
    state.distance =
        obj.at("distance").is_null() ? 0.0 : obj.at("distance").as_double();
    state.distance_remaining = obj.at("distance_remaining").is_null()
                                   ? 0.0
                                   : obj.at("distance_remaining").as_double();
    state.h_dev = obj.at("h_dev").is_null() ? 0.0 : obj.at("h_dev").as_double();
    state.ahrs_x =
        obj.at("ahrs_x").is_null() ? 0.0 : obj.at("ahrs_x").as_double();
    state.ahrs_y =
        obj.at("ahrs_y").is_null() ? 0.0 : obj.at("ahrs_y").as_double();
    state.ahrs_z =
        obj.at("ahrs_z").is_null() ? 0.0 : obj.at("ahrs_z").as_double();
    state.ahrs_h_dev =
        obj.at("ahrs_h_dev").is_null() ? 0.0 : obj.at("ahrs_h_dev").as_double();
    state.ahrs_speed =
        obj.at("ahrs_speed").is_null() ? 0.0 : obj.at("ahrs_speed").as_double();
    state.odometer_distance = obj.at("odometer_distance").is_null()
                                  ? 0.0
                                  : obj.at("odometer_distance").as_double();
    state.ahrs_surface_distance =
        obj.at("ahrs_surface_distance").is_null()
            ? 0.0
            : obj.at("ahrs_surface_distance").as_double();
    return state;
}

} // namespace json
} // namespace boost

#endif
