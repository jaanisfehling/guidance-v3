#include "utils.hpp"
#include <format>
#include <iostream>
#include <stdint.h>

std::string getenv_default(const std::string &key,
                           const std::string &default_value) {
    std::string env_str;
    char *env_ptr = getenv(key.c_str());
    if (env_ptr == NULL) {
        std::cerr << key + " not set, using default: " + default_value
                  << std::endl;
        env_str = default_value;
    } else {
        env_str = env_ptr;
    }
    return env_str;
}

std::string nmea_checksum(const std::string &sentence) {
    uint8_t checksum = 0;
    for (char c : sentence) {
        checksum ^= (uint8_t)c;
    }
    return std::format("{:02X}", checksum);
}
