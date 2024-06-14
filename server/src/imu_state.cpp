#include "imu_state.hpp"
#include <GeographicLib/Geodesic.hpp>

using namespace GeographicLib;

IMUState::IMUState()
{
    lat = 0.0;
    lon = 0.0;
    alt = 0.0;
    heading = 0.0;
    roll = 0.0;
    pitch = 0.0;
    speed = 0.0;
    distance = 0.0;
    distance_remaining = 0.0;
    h_dev = 0.0;
}

IMUState::IMUState(IMUState start, double distance, double azimuth, double depth)
{
    IMUState target;
    double azi2;
    Geodesic::WGS84().Direct(start.lat, start.lon, azimuth, distance, target.lat, target.lon, azi2);
    target.alt = start.alt - depth;
    target.heading = azi2;
    target.roll = 0.0;
    target.pitch = 0.0;
    target.speed = 0.0;
    set_tunneled_distance(start);
    target.distance_remaining = 0.0;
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
        && h_dev == 0.0;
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
    return azi1;
}

void
IMUState::set_horizontal_deviation(IMUState& start, double target_tunnel_heading)
{
    double target_lat, target_lon, target_azi;
    Geodesic::WGS84().Direct(start.lat, start.lon, target_tunnel_heading, distance, target_lat, target_lon, target_azi);
    double azi1, azi2;
    Geodesic::WGS84().Inverse(lat, lon, target_lat, target_lon, h_dev, azi1, azi2);
    
    // h_dev will always be positive
    if (target_tunnel_heading > azi1) {
        h_dev = -h_dev;
    }
}
