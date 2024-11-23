#include "log.hpp"
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/sinks/text_file_backend.hpp>
#include <boost/log/sources/record_ostream.hpp>
#include <boost/log/sources/severity_logger.hpp>
#include <boost/log/support/date_time.hpp>
#include <boost/log/utility/setup/common_attributes.hpp>
#include <boost/log/utility/setup/console.hpp>
#include <boost/log/utility/setup/file.hpp>

namespace logging = boost::log;
namespace sinks = boost::log::sinks;
namespace keywords = boost::log::keywords;
namespace expr = boost::log::expressions;

void init_logging() {
    // Add common attributes: TimeStamp, ProcessID, ThreadID
    logging::add_common_attributes();

    // Setup console output
    logging::add_console_log(
        std::cout,
        keywords::format =
            (expr::stream << "["
                          << expr::format_date_time<boost::posix_time::ptime>(
                                 "TimeStamp", "%Y-%m-%d %H:%M:%S.%f")
                          << "] "
                          << "[" << logging::trivial::severity << "] "
                          << expr::smessage));

    // Setup file output (with rotation)
    logging::add_file_log(
        keywords::file_name =
            "/var/log/navigation/navigation_%Y%m%d_%H%M%S_%N.log",
        keywords::rotation_size = 10 * 1024 * 1024, // 10 MB
        keywords::max_files = 10,
        keywords::format =
            (expr::stream << "["
                          << expr::format_date_time<boost::posix_time::ptime>(
                                 "TimeStamp", "%Y-%m-%d %H:%M:%S.%f")
                          << "] "
                          << "[" << logging::trivial::severity << "] "
                          << expr::smessage));

    // Set global severity filter
    logging::core::get()->set_filter(logging::trivial::severity >=
                                     logging::trivial::info);
}
