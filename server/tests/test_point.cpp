#include "point.hpp"
#include "gtest/gtest.h"

TEST(NavigationPointTest, test_default_constructor) {
    Point point;
    EXPECT_EQ(point.x, 0);
    EXPECT_EQ(point.y, 0);
    EXPECT_EQ(point.z, 0);
}

TEST(NavigationPointTest, test_constructor) {
    Point point(1, 2, 3);
    EXPECT_EQ(point.x, 1);
    EXPECT_EQ(point.y, 2);
    EXPECT_EQ(point.z, 3);
}

TEST(NavigationPointTest, test_imu_state_constructor) {
    IMUState state(0, 0, 0, 0, 0, 0, 0, 0);
    state.ahrs_x = 1;
    state.ahrs_y = 2;
    state.ahrs_z = 3;
    Point point(state);
    EXPECT_EQ(point.x, 1);
    EXPECT_EQ(point.y, 2);
    EXPECT_EQ(point.z, 3);
}

TEST(NavigationPointTest, test_minus) {
    Point point(1, 2, 3);
    Point point2(1, 1, 1);
    Point result = point - point2;
    EXPECT_EQ(result.x, 0);
    EXPECT_EQ(result.y, 1);
    EXPECT_EQ(result.z, 2);
}

TEST(NavigationPointTest, test_cross) {
    Point point(1, 2, 3);
    Point point2(1, 1, 1);
    Point result = point.cross(point2);
    EXPECT_EQ(result.x, -1);
    EXPECT_EQ(result.y, 2);
    EXPECT_EQ(result.z, -1);
}

TEST(NavigationPointTest, test_magnitude) {
    Point point(1, 2, 3);
    EXPECT_FLOAT_EQ(point.magnitude(), sqrt(14));
}