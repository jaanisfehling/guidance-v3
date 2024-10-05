#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>

std::string getenv_default(const std::string &key,
                           const std::string &default_value);
std::string nmea_checksum(const std::string &sentence);
#endif
