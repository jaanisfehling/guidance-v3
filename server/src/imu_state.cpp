#include "imu_state.hpp"
#include <GeographicLib/Geodesic.hpp>
#include <iostream>
#include <cmath>

using namespace GeographicLib;

IMUState::IMUState() {}

IMUState::IMUState(double lat, double lon, float alt, float heading, float roll, float pitch, float speed)
{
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
}

IMUState::IMUState(IMUState start, double distance, double azimuth, double depth)
{
    double azi2;
    Geodesic::WGS84().Direct(start.lat, start.lon, azimuth, distance, lat, lon, azi2);
    alt = start.alt - depth;
    heading = to_360(azi2);
    roll = 0.0;
    pitch = 0.0;
    speed = 0.0;
    set_tunneled_distance(start);
    distance_remaining = 0.0;
    std::cout << "Target azimuth: " + std::to_string(heading) << std::endl;
}

bool
IMUState::is_null()
{
    return lat == 0.0
        && lon == 0.0
        && alt == 0.0
        && heading == 0.0
        && roll == 0.0
        && pitch == 0.0
        && speed == 0.0
        && distance == 0.0
        && distance_remaining == 0.0
        && h_dev == 0.0
        && ahrs_x == 0.0
        && ahrs_y == 0.0
        && ahrs_z == 0.0;
}

void
IMUState::set_tunneled_distance(IMUState& start) {
    double azi1, azi2;
    Geodesic::WGS84().Inverse(start.lat, start.lon, lat, lon, distance, azi1, azi2);
}

void
IMUState::set_remaining_distance(IMUState& target) {
    double azi1, azi2;
    Geodesic::WGS84().Inverse(lat, lon, target.lat, target.lon, distance_remaining, azi1, azi2);
}

double
IMUState::calculate_target_tunnel_heading(IMUState& target)
{
    double s12, azi1, azi2;
    Geodesic::WGS84().Inverse(lat, lon, target.lat, target.lon, s12, azi1, azi2);
    azi1 = to_360(azi1);
    std::cout << "Tunnel heading set to: " << azi1 << std::endl;
    return azi1;
}

// Calculate distance from current point to point on optimal path
void
IMUState::set_horizontal_deviation(IMUState& start, double target_tunnel_heading)
{
    // Calculate point on optimal path with current distance
    double optimal_lat, optimal_lon, optimal_azi;
    Geodesic::WGS84().Direct(start.lat, start.lon, target_tunnel_heading, distance, optimal_lat, optimal_lon, optimal_azi);
    optimal_azi = to_360(optimal_azi);

    // Calcuate distance between optimal point and current point (and save in h_dev)
    double azi1, azi2;
    Geodesic::WGS84().Inverse(lat, lon, optimal_lat, optimal_lon, h_dev, azi1, azi2);

    // Calculate if the shortest path is to the left or right of the optimal path
    if (optimal_azi < 180) {
        if (heading < optimal_azi || heading > optimal_azi + 180)
            h_dev *= -1;
    } else {
        if (heading > optimal_azi || heading < optimal_azi - 180)
            h_dev *= -1;
    }
}

double
IMUState::to_360(double azi)
{
    return azi < 0 ? azi + 360 : azi;
}

void
IMUState::dead_reckoning(IMUState& previous, float distance_since_previous_state)
{
    double heading_rad = to_radians(heading);
    double roll_rad = to_radians(roll);
    double pitch_rad = to_radians(pitch);

    double delta_x = distance_since_previous_state * cos(heading_rad) * cos(pitch_rad);
    double delta_y = distance_since_previous_state * sin(heading_rad) * cos(pitch_rad);
    double delta_z = distance_since_previous_state * sin(pitch_rad);

    ahrs_x = previous.ahrs_x + delta_x;
    ahrs_y = previous.ahrs_y + delta_y;
    ahrs_z = previous.ahrs_z + delta_z;
}

double IMUState::to_radians(double degrees)
{
    return degrees * (M_PI / 180);
}
