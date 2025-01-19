#include "nav/point2d.hpp"
#include "gtest/gtest.h"

TEST(NavigationPoint2DTest, test_default_constructor) {
    Point2D point;
    EXPECT_EQ(point.x, 0);
    EXPECT_EQ(point.y, 0);
}

TEST(NavigationPoint2DTest, test_constructor) {
    Point2D point(1, 2);
    EXPECT_EQ(point.x, 1);
    EXPECT_EQ(point.y, 2);
}

TEST(NavigationPoint2DTest, test_imu_state_constructor) {
    IMUState state(0, 0, 0, 0, 0, 0, 0, 0);
    state.ahrs_x = 1;
    state.ahrs_y = 2;
    Point2D point(state);
    EXPECT_EQ(point.x, 1);
    EXPECT_EQ(point.y, 2);
}

TEST(NavigationPoint2DTest, test_minus) {
    Point2D point(1, 2);
    Point2D point2(1, 1);
    Point2D result = point - point2;
    EXPECT_EQ(result.x, 0);
    EXPECT_EQ(result.y, 1);
}

TEST(NavigationPoint2DTest, test_cross) {
    Point2D point(1, 2);
    Point2D point2(1, 1);
    double result = point.cross(point2);
    EXPECT_EQ(result, -1);
}

TEST(NavigationPoint2DTest, test_magnitude) {
    Point2D point(2, 4);
    EXPECT_DOUBLE_EQ(point.magnitude(), sqrt(2 * 2 + 4 * 4));
}