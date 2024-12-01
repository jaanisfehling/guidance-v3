#ifndef IMU_STATE_HPP
#define IMU_STATE_HPP

#include <boost/json.hpp>
#include <string>

using namespace boost::json;

class IMUState {
  public:
    double lat;
    double lon;
    double alt;
    double heading; // 0 - 360
    double roll;    // -180 - 180
    double pitch;   // -90 - 90
    double ins_speed;
    double ins_distance;
    double ins_distance_remaining;
    double ins_h_dev;
    // Dead reckoning/AHRS mode
    double ahrs_x;
    double ahrs_y;
    double ahrs_z;
    double ahrs_h_dev;
    double ahrs_speed;
    double odometer_distance;
    double ahrs_surface_distance;
    double ahrs_surface_distance_remaining;
    double offset_ahrs_x;
    double offset_ahrs_y;
    double offset_ahrs_z;
    double offset_ahrs_surface_distance_remaining;
    // Status info
    double heading_std_dev;

    IMUState();
    IMUState(double lat, double lon, double alt, double heading, double roll,
             double pitch, double ins_speed, double heading_std_dev);
    // Constructor for target state
    IMUState(IMUState &start, double distance, double azimuth, double depth);

    bool is_null();
    void set_ins_tunneled_distance(IMUState &start);
    void set_ins_remaining_distance(IMUState &target);
    void set_ins_horizontal_deviation(IMUState &start, IMUState &target);
    void dead_reckoning(IMUState &previous,
                        double distance_since_previous_state);
    void offset_dead_reckoning(IMUState &previous,
                               double distance_since_previous_state,
                               IMUState &start);
    void set_ahrs_horizontal_deviation(IMUState &start, IMUState &target);
    void set_ahrs_surface_distance_remaining(IMUState &target);
    static double to_0_360_range(double degrees);
    static double to_radians(double degrees);
    static double normalize_heading(double degrees);
    static double normalize_pitch(double degrees);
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
    json["ins_speed"] = state.ins_speed;
    json["ins_distance"] = state.ins_distance;
    json["ins_distance_remaining"] = state.ins_distance_remaining;
    json["ins_h_dev"] = state.ins_h_dev;
    json["ahrs_x"] = state.ahrs_x;
    json["ahrs_y"] = state.ahrs_y;
    json["ahrs_z"] = state.ahrs_z;
    json["ahrs_h_dev"] = state.ahrs_h_dev;
    json["ahrs_speed"] = state.ahrs_speed;
    json["odometer_distance"] = state.odometer_distance;
    json["ahrs_surface_distance"] = state.ahrs_surface_distance;
    json["ahrs_surface_distance_remaining"] =
        state.ahrs_surface_distance_remaining;
    json["offset_ahrs_x"] = state.offset_ahrs_x;
    json["offset_ahrs_y"] = state.offset_ahrs_y;
    json["offset_ahrs_z"] = state.offset_ahrs_z;
    json["offset_ahrs_surface_distance_remaining"] =
        state.offset_ahrs_surface_distance_remaining;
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
        obj.at("ins_speed").is_null() ? 0.0 : obj.at("ins_speed").as_double(),
        obj.at("heading_std_dev").is_null()
            ? 0.0
            : obj.at("heading_std_dev").as_double());
    state.ins_distance = obj.at("ins_distance").is_null()
                             ? 0.0
                             : obj.at("ins_distance").as_double();
    state.ins_distance_remaining =
        obj.at("ins_distance_remaining").is_null()
            ? 0.0
            : obj.at("ins_distance_remaining").as_double();
    state.ins_h_dev =
        obj.at("ins_h_dev").is_null() ? 0.0 : obj.at("ins_h_dev").as_double();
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
    state.ahrs_surface_distance_remaining =
        obj.at("ahrs_surface_distance_remaining").is_null()
            ? 0.0
            : obj.at("ahrs_surface_distance_remaining").as_double();
    state.offset_ahrs_x = obj.at("offset_ahrs_x").is_null()
                              ? 0.0
                              : obj.at("offset_ahrs_x").as_double();
    state.offset_ahrs_y = obj.at("offset_ahrs_y").is_null()
                              ? 0.0
                              : obj.at("offset_ahrs_y").as_double();
    state.offset_ahrs_z = obj.at("offset_ahrs_z").is_null()
                              ? 0.0
                              : obj.at("offset_ahrs_z").as_double();
    state.offset_ahrs_surface_distance_remaining =
        obj.at("offset_ahrs_surface_distance_remaining").is_null()
            ? 0.0
            : obj.at("offset_ahrs_surface_distance_remaining").as_double();
    return state;
}

} // namespace json
} // namespace boost

#endif
