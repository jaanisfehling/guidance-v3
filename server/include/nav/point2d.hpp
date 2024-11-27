#ifndef POINT2D_HPP
#define POINT2D_HPP

#include "nav/imu_state.hpp"

class Point2D {
  public:
    double x;
    double y;

    Point2D();
    Point2D(double x, double y);
    Point2D(IMUState &state);
    Point2D operator-(const Point2D &p);
    double cross(const Point2D &p);
    double magnitude();
};

#endif