#define BOOST_TEST_MODULE Utils
#include "utils.hpp"
#include <boost/test/included/unit_test.hpp>

BOOST_AUTO_TEST_CASE(test_getenv_default) {
    setenv("TEST_ENV_VAR", "test_value", 1);
    BOOST_CHECK_EQUAL(getenv_default("TEST_ENV_VAR", "default_value"),
                      "test_value");
    BOOST_CHECK_EQUAL(getenv_default("NON_EXISTENT_ENV_VAR", "default_value"),
                      "default_value");
}

BOOST_AUTO_TEST_CASE(test_nmea_checksum) {
    BOOST_CHECK_EQUAL(nmea_checksum("test"), "16");
    BOOST_CHECK_EQUAL(nmea_checksum("test2"), "24");
    BOOST_CHECK_EQUAL(nmea_checksum("test3"), "25");
    BOOST_CHECK_EQUAL(nmea_checksum("XYZABC"), "1B");
    BOOST_CHECK_EQUAL(nmea_checksum(",+1234567890"), "06");
}