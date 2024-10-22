#include "utils.hpp"
#include "gtest/gtest.h"

TEST(NavigationUtilsTest, test_getenv_default) {
    setenv("TEST_ENV_VAR", "test_value", 1);
    EXPECT_EQ(getenv_default("TEST_ENV_VAR", "default_value"), "test_value");
    EXPECT_EQ(getenv_default("NON_EXISTENT_ENV_VAR", "default_value"),
              "default_value");
}

TEST(NavigationUtilsTest, test_nmea_checksum) {
    EXPECT_EQ(nmea_checksum("test"), "16");
    EXPECT_EQ(nmea_checksum("test2"), "24");
    EXPECT_EQ(nmea_checksum("test3"), "25");
    EXPECT_EQ(nmea_checksum("XYZABC"), "1B");
    EXPECT_EQ(nmea_checksum(",+1234567890"), "06");
}