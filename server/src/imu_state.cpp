#include "imu_state.hpp"
#include <GeographicLib/Geodesic.hpp>
#include <cmath>
#include <iostream>
// Include this only once globally
#include <boost/json/src.hpp>

using namespace GeographicLib;

IMUState::IMUState() {}

IMUState::IMUState(double lat, double lon, float alt, float heading, float roll,
                   float pitch, float speed, float heading_std_dev) {
    this->lat = lat;
    this->lon = lon;
    this->alt = alt;
    this->heading = heading;
    this->roll = roll;
    this->pitch = pitch;
    this->speed = speed;
    distance = 0.0;
    distance_remaining = 0.0;
    h_dev = 0.0;
    ahrs_x = 0.0;
    ahrs_y = 0.0;
    ahrs_z = 0.0;
    ahrs_h_dev = 0.0;
    ahrs_speed = 0.0;
    this->heading_std_dev = heading_std_dev;
}

// Constructor for the target state
// TODO: rename azimuth into "delta from start heading"
// TODO: set ahrs position
IMUState::IMUState(IMUState &start, double distance, double azimuth,
                   double depth) {
    double azi2;
    Geodesic::WGS84().Direct(start.lat, start.lon, azimuth, distance, lat, lon,
                             azi2);
    alt = start.alt - depth;
    heading = 90 - to_0_360_range(azi2);
    roll = 0.0;
    pitch = 0.0;
    speed = 0.0;
    set_tunneled_distance(start);
    distance_remaining = 0.0;
    std::cout << "Target azimuth: " + std::to_string(heading) << std::endl;
}

bool IMUState::is_null() {
    return lat == 0.0 && lon == 0.0 && alt == 0.0 && heading == 0.0 &&
           roll == 0.0 && pitch == 0.0 && speed == 0.0 && distance == 0.0 &&
           distance_remaining == 0.0 && h_dev == 0.0 && ahrs_x == 0.0 &&
           ahrs_y == 0.0 && ahrs_z == 0.0 && ahrs_h_dev == 0.0;
}

void IMUState::set_tunneled_distance(IMUState &start) {
    double azi1, azi2;
    Geodesic::WGS84().Inverse(start.lat, start.lon, lat, lon, distance, azi1,
                              azi2);
}

void IMUState::set_remaining_distance(IMUState &target) {
    double azi1, azi2;
    Geodesic::WGS84().Inverse(lat, lon, target.lat, target.lon,
                              distance_remaining, azi1, azi2);
}

// Research difference between azimuth1 and azimuth2
double IMUState::calculate_target_tunnel_heading(IMUState &target) {
    double s12, azi1, azi2;
    Geodesic::WGS84().Inverse(lat, lon, target.lat, target.lon, s12, azi1,
                              azi2);
    azi1 = to_0_360_range(azi1);
    double target_tunnel_heading = 90 - azi1;
    std::cout << "Tunnel heading set to: " << target_tunnel_heading
              << std::endl;
    return target_tunnel_heading;
}

// TODO: Calculate distance to trajectory and not to the last point on
// trajectory Calculate distance from current point to point on optimal path
void IMUState::set_horizontal_deviation(IMUState &prev,
                                        double prev_optimal_heading) {
    // this func is called after calling calculate_target_tunnel_heading
    // the value that the function calculate_target_tunnel_heading return is the
    // prev_optimal_heading
    //=> prev_optimal_heading is in degrees

    // Calculate point on optimal path with current distance
    double optimal_lat, optimal_lon, optimal_azi;
    // instaed of calculating the optimal point from the start, calculate the
    // optimal point from the PREVIOUS State

    //////////////////!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! IS IT IN RAD ??????
    double prev_azi = to_radians(90 - prev_optimal_heading);
    Geodesic::WGS84().Direct(prev.lat, prev.lon, prev_azi, distance,
                             optimal_lat, optimal_lon, optimal_azi);

    optimal_azi = to_0_360_range(optimal_azi);

    // Calcuate distance between optimal point and current point (and save in
    // h_dev)
    double azi1, azi2;
    Geodesic::WGS84().Inverse(lat, lon, optimal_lat, optimal_lon, h_dev, azi1,
                              azi2);

    // Calculate if the shortest path is to the left or right of the optimal
    // path
    double optimal_heading = 90 - optimal_azi;
    float diff = optimal_heading - heading;
    if (diff > 180)
        diff -= 360;
    else if (diff < -180)
        diff += 360;
    if (diff < 0)
        h_dev *= -1;
}

void IMUState::dead_reckoning(IMUState &previous,
                              float distance_since_previous_state,
                              IMUState &start) {

    float heading_rad = to_radians(previous.heading); // rotation around z axis
    float pitch_rad = to_radians(previous.pitch); // rotation around the y axis

    float delta_x =
        distance_since_previous_state * cos(heading_rad) * cos(pitch_rad);
    float delta_y =
        distance_since_previous_state * sin(heading_rad) * cos(pitch_rad);
    float delta_z = distance_since_previous_state * sin(pitch_rad);

    ahrs_x = previous.ahrs_x + delta_x;
    ahrs_y = previous.ahrs_y + delta_y;
    ahrs_z = previous.ahrs_z + delta_z;
}

void IMUState::set_ahrs_horizontal_deviation(
    IMUState &target, IMUState &previous, float distance_since_previous_state) {
    // target: the end desired destination
    // previous: the last state of the TBM
    // distance_since_previous_state

    previous.set_ahrs_remaining_distance(target);
    float prop = distance_since_previous_state / previous.distance_remaining;

    double optimal_x, optimal_y, optimal_z;
    optimal_x = previous.ahrs_x + (target.ahrs_x - previous.ahrs_x) * prop;
    optimal_y = previous.ahrs_y + (target.ahrs_y - previous.ahrs_y) * prop;
    optimal_z = previous.ahrs_z + (target.ahrs_z - previous.ahrs_z) * prop;

    ahrs_h_dev =
        sqrt(pow(optimal_x - ahrs_x, 2) +
             pow(optimal_y - ahrs_y,
                 2)); //+ pow(optimal_z - ahrs_z, 2)); bc horizontal deviation
}
void IMUState::set_ahrs_remaining_distance(IMUState &target) {
    distance_remaining = sqrt(
        pow(target.ahrs_x - ahrs_x, 2) +
        pow(target.ahrs_y - ahrs_y, 2)); //+pow(target.ahrs_z -ahrs_z , 2));
}

float IMUState::to_0_360_range(float degrees) {
    return degrees < 0 ? degrees + 360 : degrees;
}

float IMUState::to_radians(float degrees) { return degrees * (M_PI / 180); }

float IMUState::normalize_heading(float degrees) {
    while (degrees < 0)
        degrees += 360;
    while (degrees > 360)
        degrees -= 360;
    return degrees;
}

float IMUState::normalize_roll(float degrees) {
    while (degrees < -180)
        degrees += 360;
    while (degrees > 180)
        degrees -= 360;
    return degrees;
}

float IMUState::normalize_pitch(float degrees) {
    while (degrees < -90)
        degrees += 180;
    while (degrees > 90)
        degrees -= 180;
    return degrees;
}