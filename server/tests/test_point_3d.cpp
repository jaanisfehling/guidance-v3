#include "nav/point3d.hpp"
#include "gtest/gtest.h"

TEST(NavigationPoint3DTest, test_default_constructor) {
    Point3D point;
    EXPECT_EQ(point.x, 0);
    EXPECT_EQ(point.y, 0);
    EXPECT_EQ(point.z, 0);
}

TEST(NavigationPoint3DTest, test_constructor) {
    Point3D point(1, 2, 3);
    EXPECT_EQ(point.x, 1);
    EXPECT_EQ(point.y, 2);
    EXPECT_EQ(point.z, 3);

    Point3D point2(1, 2);
    EXPECT_EQ(point2.x, 1);
    EXPECT_EQ(point2.y, 2);
    EXPECT_EQ(point2.z, 1);
}

TEST(NavigationPoint3DTest, test_imu_state_constructor) {
    IMUState state(0, 0, 0, 0, 0, 0, 0, 0);
    state.ahrs_x = 1;
    state.ahrs_y = 2;
    state.ahrs_z = 3;
    Point3D point(state);
    EXPECT_EQ(point.x, 1);
    EXPECT_EQ(point.y, 2);
    EXPECT_EQ(point.z, 3);
}

TEST(NavigationPoint3DTest, test_minus) {
    Point3D point(1, 2, -2);
    Point3D point2(1, 1, -1);
    Point3D result = point - point2;
    EXPECT_EQ(result.x, 0);
    EXPECT_EQ(result.y, 1);
    EXPECT_EQ(result.z, -1);
}

TEST(NavigationPoint3DTest, test_cross) {
    Point3D point(1, 2, 3);
    Point3D point2(1, 1, 1);
    Point3D result = point.cross(point2);
    EXPECT_EQ(result.x, -1);
    EXPECT_EQ(result.y, 2);
    EXPECT_EQ(result.z, -1);
}

TEST(NavigationPoint3DTest, test_magnitude) {
    Point3D point(2, 4, 3);
    EXPECT_DOUBLE_EQ(point.magnitude(), sqrt(2 * 2 + 4 * 4 + 3 * 3));
}

TEST(NavigationPoint3DTest, test_norm) {
    Point3D point(2, 4, 2);
    point.norm();
    EXPECT_DOUBLE_EQ(point.x, 1);
    EXPECT_DOUBLE_EQ(point.y, 2);
    EXPECT_DOUBLE_EQ(point.z, 1);
}

TEST(NavigationPoint3DTest, test_dot) {
    Point3D point(2, 4, 2);
    Point3D point2(1, 1, 2);
    double dot = point.dot(point2);
    EXPECT_EQ(dot, 10);
}
