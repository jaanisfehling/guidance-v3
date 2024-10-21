#ifndef POINT_HPP
#define POINT_HPP

#include "imu_state.hpp"

class Point {
  public:
    float x;
    float y;
    float z;

    Point();
    Point(float x, float y, float z);
    Point(IMUState &state);
    Point operator-(const Point &p);
    Point cross(const Point &p);
    float magnitude();
};

#endif