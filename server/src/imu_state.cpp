#include "imu_state.hpp"
#include "point.hpp"
#include <GeographicLib/Geodesic.hpp>
#include <cmath>
#include <iostream>
// Include this only once globally
#include <boost/json/src.hpp>

using namespace GeographicLib;

IMUState::IMUState()
    : lat(0.0), lon(0.0), alt(0.0), heading(0.0), roll(0.0), pitch(0.0),
      ins_speed(0.0), ins_distance(0.0), ins_distance_remaining(0.0),
      ins_h_dev(0.0), ahrs_x(0.0), ahrs_y(0.0), ahrs_z(0.0), ahrs_h_dev(0.0),
      ahrs_speed(0.0), odometer_distance(0.0), ahrs_surface_distance(0.0),
      ahrs_surface_distance_remaining(0.0), offset_ahrs_x(0.0),
      offset_ahrs_y(0.0), offset_ahrs_z(0.0),
      offset_ahrs_surface_distance_remaining(0.0), heading_std_dev(0.0) {}

IMUState::IMUState(double lat, double lon, float alt, float heading, float roll,
                   float pitch, float ins_speed, float heading_std_dev)
    : lat(lat), lon(lon), alt(alt), heading(heading), roll(roll), pitch(pitch),
      ins_speed(ins_speed), ins_distance(0.0), ins_distance_remaining(0.0),
      ins_h_dev(0.0), ahrs_x(0.0), ahrs_y(0.0), ahrs_z(0.0), ahrs_h_dev(0.0),
      ahrs_speed(0.0), odometer_distance(0.0), ahrs_surface_distance(0.0),
      ahrs_surface_distance_remaining(0.0), offset_ahrs_x(0.0),
      offset_ahrs_y(0.0), offset_ahrs_z(0.0),
      offset_ahrs_surface_distance_remaining(0.0),
      heading_std_dev(heading_std_dev) {}

IMUState::IMUState(IMUState &start, double distance, double azimuth,
                   double depth) {
    double azi2;
    Geodesic::WGS84().Direct(start.lat, start.lon, azimuth, distance, lat, lon,
                             azi2);
    alt = start.alt - depth;
    heading = to_0_360_range(azi2);
    roll = 0.0;
    pitch = 0.0;
    ins_speed = 0.0;
    set_ins_tunneled_distance(start);
    ins_distance_remaining = 0.0;
    std::cout << "Target azimuth: " + std::to_string(heading) << std::endl;
    ins_h_dev = 0.0;
    ahrs_x = 0.0;
    ahrs_y = 0.0;
    ahrs_z = 0.0;
    ahrs_h_dev = 0.0;
    ahrs_speed = 0.0;
    odometer_distance = 0.0;
    ahrs_surface_distance = 0.0;
    ahrs_surface_distance_remaining = 0.0;
    offset_ahrs_x = 0.0;
    offset_ahrs_y = 0.0;
    offset_ahrs_z = 0.0;
    offset_ahrs_surface_distance_remaining = 0.0;
    heading_std_dev = 0.0;
    dead_reckoning(start, distance);
    offset_dead_reckoning(start, distance, start);
}

bool IMUState::is_null() {
    return lat == 0.0 && lon == 0.0 && alt == 0.0 && heading == 0.0 &&
           roll == 0.0 && pitch == 0.0 && ins_speed == 0.0 &&
           ins_distance == 0.0 && ins_distance_remaining == 0.0 &&
           ins_h_dev == 0.0 && ahrs_x == 0.0 && ahrs_y == 0.0 &&
           ahrs_z == 0.0 && ahrs_h_dev == 0.0 && ahrs_speed == 0.0 &&
           odometer_distance == 0.0 && ahrs_surface_distance == 0.0 &&
           ahrs_surface_distance_remaining == 0.0 && offset_ahrs_x == 0.0 &&
           offset_ahrs_y == 0.0 && offset_ahrs_z == 0.0 &&
           heading_std_dev == 0.0;
}

void IMUState::set_ins_tunneled_distance(IMUState &start) {
    double azi1, azi2;
    Geodesic::WGS84().Inverse(start.lat, start.lon, lat, lon, ins_distance,
                              azi1, azi2);
}

void IMUState::set_ins_remaining_distance(IMUState &target) {
    double azi1, azi2;
    Geodesic::WGS84().Inverse(lat, lon, target.lat, target.lon,
                              ins_distance_remaining, azi1, azi2);
}

// Research difference between azimuth1 and azimuth2
double IMUState::calculate_ins_target_tunnel_heading(IMUState &target) {
    double s12, azi1, azi2;
    Geodesic::WGS84().Inverse(lat, lon, target.lat, target.lon, s12, azi1,
                              azi2);
    azi1 = to_0_360_range(azi1);
    std::cout << "Tunnel heading set to: " << azi1 << std::endl;
    return azi1;
}

// TODO: Calculate distance to trajectory and not to the last point on
// trajectory Calculate distance from current point to point on optimal path
void IMUState::set_ins_horizontal_deviation(IMUState &start,
                                            double target_tunnel_heading) {
    // Calculate point on optimal path with current distance
    double optimal_lat, optimal_lon, optimal_azi;
    Geodesic::WGS84().Direct(start.lat, start.lon, target_tunnel_heading,
                             ins_distance, optimal_lat, optimal_lon,
                             optimal_azi);
    optimal_azi = to_0_360_range(optimal_azi);

    // Calcuate distance between optimal point and current point (and save
    // in h_dev)
    double azi1, azi2;
    Geodesic::WGS84().Inverse(lat, lon, optimal_lat, optimal_lon, ins_h_dev,
                              azi1, azi2);

    // Calculate if the shortest path is to the left or right of the optimal
    // path
    float diff = optimal_azi - heading;
    if (diff > 180)
        diff -= 360;
    else if (diff < -180)
        diff += 360;
    if (diff < 0)
        ins_h_dev *= -1;
}

void IMUState::dead_reckoning(IMUState &previous,
                              float distance_since_previous_state) {
    float heading_rad = to_radians(previous.heading);
    float pitch_rad = to_radians(previous.pitch);

    float delta_x =
        distance_since_previous_state * cos(heading_rad) * cos(pitch_rad);
    float delta_y =
        distance_since_previous_state * sin(heading_rad) * cos(pitch_rad);
    float delta_z = distance_since_previous_state * sin(pitch_rad);

    ahrs_x = previous.ahrs_x + delta_x;
    ahrs_y = previous.ahrs_y + delta_y;
    ahrs_z = previous.ahrs_z + delta_z;

    ahrs_surface_distance = previous.ahrs_surface_distance +
                            sqrt(pow(delta_x, 2) + pow(delta_y, 2));
}

void IMUState::offset_dead_reckoning(IMUState &previous,
                                     float distance_since_previous_state,
                                     IMUState &start) {
    float offset_heading = normalize_heading(previous.heading - start.heading);
    float offset_pitch = normalize_pitch(previous.pitch - start.pitch);

    float heading_rad = to_radians(offset_heading);
    float pitch_rad = to_radians(offset_pitch);

    float delta_x =
        distance_since_previous_state * cos(heading_rad) * cos(pitch_rad);
    float delta_y =
        distance_since_previous_state * sin(heading_rad) * cos(pitch_rad);
    float delta_z = distance_since_previous_state * sin(pitch_rad);

    offset_ahrs_x = previous.offset_ahrs_x + delta_x;
    offset_ahrs_y = previous.offset_ahrs_y + delta_y;
    offset_ahrs_z = previous.offset_ahrs_z + delta_z;
}

void IMUState::set_ahrs_horizontal_deviation(IMUState &start,
                                             IMUState &target) {
    Point line_vector = Point(target) - Point(start);
    float line_length = line_vector.magnitude();
    if (line_length < std::numeric_limits<float>::epsilon()) {
        ahrs_h_dev = (Point(*this) - Point(start)).magnitude();
        return;
    }

    Point point_vector = Point(*this) - Point(start);
    Point cross_product = point_vector.cross(line_vector);

    ahrs_h_dev = cross_product.magnitude() / line_length;

    float diff = start.heading - heading;
    if (diff > 180)
        diff -= 360;
    else if (diff < -180)
        diff += 360;
    if (diff < 0)
        ahrs_h_dev *= -1;
}

void IMUState::set_ahrs_surface_distance_remaining(IMUState &target) {
    ahrs_surface_distance_remaining =
        sqrt(pow(target.ahrs_x - ahrs_x, 2) + pow(target.ahrs_y - ahrs_y, 2));
    offset_ahrs_surface_distance_remaining =
        sqrt(pow(target.offset_ahrs_x - offset_ahrs_x, 2) +
             pow(target.offset_ahrs_y - offset_ahrs_y, 2));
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
