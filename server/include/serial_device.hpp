#ifndef SERIAL_DEVICE_HPP
#define SERIAL_DEVICE_HPP

#include <atomic>
#include <boost/asio.hpp>
#include <boost/asio/serial_port.hpp>
#include <boost/system/system_error.hpp>
#include <string>
#include <vector>

class SerialDevice {
  public:
    SerialDevice(std::string message_to_find);

  private:
    std::atomic<bool> search_found;
    std::string found_port;

    std::vector<std::string> enumerate_serial_ports();
    std::string find_serial_port_with_message(const std::string &search_str);
    void async_read_handler(const boost::system::error_code &ec,
                            std::size_t bytes_transferred,
                            const std::string &port_name, char *buffer,
                            std::string &collected_data,
                            const std::string &search_str,
                            boost::asio::serial_port &serial);
    void start_async_read(boost::asio::io_service &io_service,
                          const std::string &port_name,
                          const std::string &search_str);
};

#endif