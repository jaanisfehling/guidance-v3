#ifndef LOG_HPP
#define LOG_HPP

#include <boost/log/trivial.hpp>
#include <iostream>

// #define LOG(severity) BOOST_LOG_TRIVIAL(severity)
#define LOG(severity) std::cout << "\n"

void init_logging();

#endif