#include "nav/point2d.hpp"

Point2D::Point2D() {
    x = 0;
    y = 0;
}

Point2D::Point2D(double x, double y) : x(x), y(y) {}

Point2D::Point2D(IMUState &state) : x(state.ahrs_x), y(state.ahrs_y) {}

Point2D Point2D::operator-(const Point2D &p) {
    return Point2D(x - p.x, y - p.y);
}

double Point2D::cross(const Point2D &p) { return x * p.y - y * p.x; }

double Point2D::magnitude() { return sqrt(x * x + y * y); }
