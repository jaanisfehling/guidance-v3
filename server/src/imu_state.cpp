#include "imu_state.hpp"
#include "point2d.hpp"
#include "point3d.hpp"
#include <GeographicLib/Geodesic.hpp>
#include <GeographicLib/Gnomonic.hpp>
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

void IMUState::set_ins_horizontal_deviation(IMUState &start, IMUState &target) {
    // Problem: Geodesic between a point (current) and a line (from start to
    // target)
    // Solution:
    // https://sourceforge.net/p/geographiclib/discussion/1026621/thread/21aaff9f/#8a93
    const Gnomonic gn(Geodesic::WGS84());
    double lat0 = (start.lat + target.lat) / 2;
    // Possibly need to deal with longitudes wrapping around
    double lon0 = (start.lon + target.lon) / 2;
    for (int i = 0; i < 10; ++i) {
        double xa1, ya1, xa2, ya2;
        double xb1, yb1;
        gn.Forward(lat0, lon0, start.lat, start.lon, xa1, ya1);
        gn.Forward(lat0, lon0, target.lat, target.lon, xa2, ya2);
        gn.Forward(lat0, lon0, lat, lon, xb1, yb1);
        // See Hartley and Zisserman, Multiple View Geometry, Sec. 2.2.1
        Point3D va1(xa1, ya1);
        Point3D va2(xa2, ya2);
        // la is homogeneous representation of line A1,A2
        Point3D la = va1.cross(va2);
        Point3D vb1(xb1, yb1);
        // lb is homogeneous representation of line thru B1 perpendicular to la
        Point3D lb(la.y, -la.x, la.x * yb1 - la.y * xb1);
        // p0 is homogeneous representation of intersection of la and lb
        Point3D p0 = la.cross(lb);
        p0.norm();
        double lat1, lon1;
        gn.Reverse(lat0, lon0, p0.x, p0.y, lat1, lon1);
        lat0 = lat1;
        lon0 = lon1;
    }
    double azi1, azi2;
    Geodesic::WGS84().Inverse(lat, lon, lat0, lon0, ins_h_dev, azi1, azi2);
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
    Point2D line_vector = Point2D(target) - Point2D(start);
    double line_length = line_vector.magnitude();
    if (line_length < std::numeric_limits<float>::epsilon()) {
        ahrs_h_dev = (Point2D(*this) - Point2D(start)).magnitude();
        return;
    }

    Point2D point_vector = Point2D(*this) - Point2D(start);
    ahrs_h_dev = point_vector.cross(line_vector) / line_length;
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

float IMUState::normalize_pitch(float degrees) {
    while (degrees < -90)
        degrees += 180;
    while (degrees > 90)
        degrees -= 180;
    return degrees;
}
