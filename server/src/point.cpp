#include "point.hpp"

Point::Point() {
    x = 0;
    y = 0;
    z = 0;
}

Point::Point(float x, float y, float z) : x(x), y(y), z(z) {}

Point::Point(IMUState &state)
    : x(state.ahrs_x), y(state.ahrs_y), z(state.ahrs_z) {}

Point Point::operator-(const Point &p) {
    return Point(x - p.x, y - p.y, z - p.z);
}

Point Point::cross(const Point &p) {
    return Point(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
}

float Point::magnitude() { return sqrt(x * x + y * y + z * z); }
