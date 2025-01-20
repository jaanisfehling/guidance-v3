#include "nav/point3d.hpp"

Point3D::Point3D() {
    x = 0;
    y = 0;
    z = 0;
}

Point3D::Point3D(double x, double y, double z) : x(x), y(y), z(z) {}

Point3D::Point3D(IMUState &state)
    : x(state.ahrs_x), y(state.ahrs_y), z(state.ahrs_z) {}

Point3D Point3D::operator-(const Point3D &p) {
    return Point3D(x - p.x, y - p.y, z - p.z);
}

Point3D Point3D::cross(const Point3D &p) {
    return Point3D(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
}

double Point3D::magnitude() { return sqrt(x * x + y * y + z * z); }

void Point3D::norm() {
    x /= z;
    y /= z;
    z = 1;
}

double Point3D::dot(const Point3D &p) { return x * p.x + y * p.y + z * p.z; }