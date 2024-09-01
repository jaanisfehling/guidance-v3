#include "utils.hpp"
#include <iostream>

std::string getenv_default(const std::string key,
                           const std::string default_value) {
    std::string env_str;
    char *env_ptr = getenv(key.c_str());
    if (env_ptr == NULL) {
        std::cerr << key + " not set, using default: " + default_value
                  << std::endl;
        env_str = "mongodb://127.0.0.1:27017/";
    } else {
        env_str = env_ptr;
    }
    return env_str;
}