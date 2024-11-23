#ifndef LOG_HPP
#define LOG_HPP

#include <boost/log/trivial.hpp>

#define LOG(severity) BOOST_LOG_TRIVIAL(severity)

void init_logging();

#endif