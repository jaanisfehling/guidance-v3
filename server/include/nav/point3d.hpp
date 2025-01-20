#ifndef POINT3D_HPP
#define POINT3D_HPP

#include "nav/imu_state.hpp"

class Point3D {
  public:
    double x;
    double y;
    double z;

    Point3D();
    Point3D(double x, double y, double z = 1);
    Point3D(IMUState &state);
    Point3D operator-(const Point3D &p);
    Point3D cross(const Point3D &p);
    double magnitude();
    void norm();
    double dot(const Point3D &p);
};

#endif