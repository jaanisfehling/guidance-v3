#include "nav/imu_state.hpp"
#include "gtest/gtest.h"

TEST(NavigationIMUStateTest, test_default_constructor) {
    IMUState imu_state;
    EXPECT_TRUE(imu_state.is_null());
}

TEST(NavigationIMUStateTest, test_constructor) {
    IMUState imu_state(1, 2, 3, 4, 5, 6, 7, 8);
    EXPECT_EQ(imu_state.lat, 1);
    EXPECT_EQ(imu_state.lon, 2);
    EXPECT_EQ(imu_state.alt, 3);
    EXPECT_EQ(imu_state.heading, 4);
    EXPECT_EQ(imu_state.roll, 5);
    EXPECT_EQ(imu_state.pitch, 6);
    EXPECT_EQ(imu_state.ins_speed, 7);
    EXPECT_EQ(imu_state.heading_std_dev, 8);
}

TEST(NavigationIMUStateTest, test_is_null) {
    IMUState imu_state;
    EXPECT_TRUE(imu_state.is_null());
    IMUState imu_state2(1, 2, 3, 4, 5, 6, 7, 8);
    EXPECT_FALSE(imu_state2.is_null());
}

TEST(NavigationIMUStateTest, test_dead_reckoning) {
    IMUState imu_state;
    IMUState previous;
    imu_state.dead_reckoning(previous, 1);
    EXPECT_NEAR(imu_state.ahrs_x, 1, 0.0000001);
    EXPECT_NEAR(imu_state.ahrs_y, 0, 0.0000001);
    EXPECT_NEAR(imu_state.ahrs_z, 0, 0.0000001);

    IMUState imu_state2;
    IMUState previous2;
    previous2.heading = 90;
    imu_state2.dead_reckoning(previous2, 1);
    EXPECT_NEAR(imu_state2.ahrs_x, 0, 0.0000001);
    EXPECT_NEAR(imu_state2.ahrs_y, 1, 0.0000001);
    EXPECT_NEAR(imu_state2.ahrs_z, 0, 0.0000001);

    IMUState imu_state3;
    IMUState previous3;
    previous3.heading = 90;
    previous3.pitch = 90;
    imu_state3.dead_reckoning(previous3, 1);
    EXPECT_NEAR(imu_state3.ahrs_x, 0, 0.0000001);
    EXPECT_NEAR(imu_state3.ahrs_y, 0, 0.0000001);
    EXPECT_NEAR(imu_state3.ahrs_z, 1, 0.0000001);
}

TEST(NavigationIMUStateTest, test_offset_dead_reckoning) {
    IMUState imu_state;
    IMUState previous;
    IMUState target;
    imu_state.offset_dead_reckoning(previous, 1, target);
    EXPECT_NEAR(imu_state.offset_ahrs_x, 1, 0.0000001);
    EXPECT_NEAR(imu_state.offset_ahrs_y, 0, 0.0000001);
    EXPECT_NEAR(imu_state.offset_ahrs_z, 0, 0.0000001);

    IMUState imu_state2;
    IMUState previous2;
    IMUState target2;
    previous2.heading = 90;
    imu_state2.offset_dead_reckoning(previous2, 1, target2);
    EXPECT_NEAR(imu_state2.offset_ahrs_x, 0, 0.0000001);
    EXPECT_NEAR(imu_state2.offset_ahrs_y, 1, 0.0000001);
    EXPECT_NEAR(imu_state2.offset_ahrs_z, 0, 0.0000001);

    IMUState imu_state3;
    IMUState previous3;
    IMUState target3;
    previous3.heading = 90;
    previous3.pitch = 90;
    imu_state3.offset_dead_reckoning(previous3, 1, target3);
    EXPECT_NEAR(imu_state3.offset_ahrs_x, 0, 0.0000001);
    EXPECT_NEAR(imu_state3.offset_ahrs_y, 0, 0.0000001);
    EXPECT_NEAR(imu_state3.offset_ahrs_z, 1, 0.0000001);

    IMUState imu_state4;
    IMUState previous4;
    IMUState target4;
    target4.heading = 111;
    previous4.heading = 111;
    imu_state4.offset_dead_reckoning(previous4, 1, target4);
    EXPECT_NEAR(imu_state4.offset_ahrs_x, 1, 0.0000001);
    EXPECT_NEAR(imu_state4.offset_ahrs_y, 0, 0.0000001);
    EXPECT_NEAR(imu_state4.offset_ahrs_z, 0, 0.0000001);

    IMUState imu_state5;
    IMUState previous5;
    IMUState target5;
    target5.pitch = 90;
    previous5.pitch = 90;
    imu_state5.offset_dead_reckoning(previous5, 1, target5);
    EXPECT_NEAR(imu_state5.offset_ahrs_x, 0, 0.0000001);
    EXPECT_NEAR(imu_state5.offset_ahrs_y, 0, 0.0000001);
    EXPECT_NEAR(imu_state5.offset_ahrs_z, 1, 0.0000001);

    IMUState imu_state6;
    IMUState previous6;
    IMUState target6;
    previous6.heading = 270;
    imu_state6.offset_dead_reckoning(previous6, 1, target6);
    EXPECT_NEAR(imu_state6.offset_ahrs_x, 0, 0.0000001);
    EXPECT_NEAR(imu_state6.offset_ahrs_y, -1, 0.0000001);
    EXPECT_NEAR(imu_state6.offset_ahrs_z, 0, 0.0000001);
}

TEST(NavigationIMUStateTest, test_set_ahrs_horizontal_deviation) {
    IMUState start;
    IMUState target;
    IMUState imu_state;
    imu_state.set_ahrs_horizontal_deviation(start, target);
    EXPECT_EQ(imu_state.ahrs_h_dev, 0);

    IMUState start2;
    IMUState target2;
    IMUState imu_state2;
    target2.ahrs_x = 1;
    imu_state2.set_ahrs_horizontal_deviation(start2, target2);
    EXPECT_EQ(imu_state2.ahrs_h_dev, 0);

    IMUState start3;
    IMUState target3;
    IMUState imu_state3;
    target3.ahrs_x = 1;
    imu_state3.ahrs_y = 1;
    imu_state3.set_ahrs_horizontal_deviation(start3, target3);
    EXPECT_EQ(imu_state3.ahrs_h_dev, 1);

    IMUState start4;
    IMUState target4;
    IMUState imu_state4;
    start4.ahrs_x = -1;
    start4.ahrs_y = 1;
    target4.ahrs_x = 1;
    target4.ahrs_y = 1;
    imu_state4.set_ahrs_horizontal_deviation(start4, target4);
    EXPECT_EQ(imu_state4.ahrs_h_dev, -1);

    IMUState start5;
    IMUState target5;
    IMUState imu_state5;
    start5.ahrs_x = -1;
    start5.ahrs_y = -1;
    target5.ahrs_x = 1;
    target5.ahrs_y = -1;
    imu_state5.set_ahrs_horizontal_deviation(start5, target5);
    EXPECT_EQ(imu_state5.ahrs_h_dev, 1);
}

TEST(NavigationIMUStateTest, test_set_ahrs_surface_distance_remaining) {
    IMUState target;
    IMUState imu_state;
    imu_state.set_ahrs_surface_distance_remaining(target);
    EXPECT_EQ(imu_state.ahrs_surface_distance_remaining, 0);

    IMUState target2;
    IMUState imu_state2;
    target2.ahrs_x = 1;
    imu_state2.set_ahrs_surface_distance_remaining(target2);
    EXPECT_EQ(imu_state2.ahrs_surface_distance_remaining, 1);

    IMUState target3;
    IMUState imu_state3;
    target3.ahrs_x = 1;
    target3.ahrs_y = 1;
    imu_state3.set_ahrs_surface_distance_remaining(target3);
    EXPECT_DOUBLE_EQ(imu_state3.ahrs_surface_distance_remaining, sqrt(2));
}

TEST(NavigationIMUStateTest, test_to_0_360_range) {
    EXPECT_EQ(IMUState::to_0_360_range(0), 0);
    EXPECT_EQ(IMUState::to_0_360_range(360), 360);
    EXPECT_EQ(IMUState::to_0_360_range(-180), 180);
    EXPECT_EQ(IMUState::to_0_360_range(-1), 359);
}

TEST(NavigationIMUStateTest, test_to_radians) {
    EXPECT_EQ(IMUState::to_radians(0), 0);
    EXPECT_DOUBLE_EQ(IMUState::to_radians(180), M_PI);
    EXPECT_DOUBLE_EQ(IMUState::to_radians(360), 2 * M_PI);
}

TEST(NavigationIMUStateTest, test_normalize_heading) {
    EXPECT_EQ(IMUState::normalize_heading(0), 0);
    EXPECT_EQ(IMUState::normalize_heading(360), 360);
    EXPECT_EQ(IMUState::normalize_heading(361), 1);
    EXPECT_EQ(IMUState::normalize_heading(-180), 180);
    EXPECT_EQ(IMUState::normalize_heading(-1), 359);
}
