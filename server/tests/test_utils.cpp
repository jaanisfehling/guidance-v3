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