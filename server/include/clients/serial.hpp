#ifndef SERIAL_HPP
#define SERIAL_HPP

#include <boost/asio.hpp>
#include <boost/utility.hpp>
#include <functional>
#include <memory>
#include <vector>

using namespace boost::asio;

class SerialImpl;

class Serial : private boost::noncopyable {
  public:
    Serial(boost::asio::io_context &io_context, const std::string &devname,
           unsigned int baud_rate,
           serial_port_base::parity opt_parity =
               serial_port_base::parity(serial_port_base::parity::none),
           serial_port_base::character_size opt_csize =
               serial_port_base::character_size(8),
           serial_port_base::flow_control opt_flow =
               serial_port_base::flow_control(
                   serial_port_base::flow_control::none),
           serial_port_base::stop_bits opt_stop =
               serial_port_base::stop_bits(serial_port_base::stop_bits::one));
    static Serial *
    fromMessage(boost::asio::io_context &io_context,
                const std::string &messageContent, unsigned int baud_rate,
                serial_port_base::parity opt_parity =
                    serial_port_base::parity(serial_port_base::parity::none),
                serial_port_base::character_size opt_csize =
                    serial_port_base::character_size(8),
                serial_port_base::flow_control opt_flow =
                    boost::asio::serial_port_base::flow_control(
                        boost::asio::serial_port_base::flow_control::none),
                boost::asio::serial_port_base::stop_bits opt_stop =
                    boost::asio::serial_port_base::stop_bits(
                        boost::asio::serial_port_base::stop_bits::one));

    ~Serial();
    void setCallback(const std::function<void(const char *, size_t)> &callback);
    void clearCallback();
    bool isOpen() const;
    bool errorStatus() const;
    void close();
    void write(const char *data, size_t size);
    void write(const std::vector<char> &data);
    void writeString(const std::string &s);
    static const int readBufferSize = 512;

  private:
    void doRead();
    void readEnd(const boost::system::error_code &error,
                 size_t bytes_transferred);
    void doWrite();
    void writeEnd(const boost::system::error_code &error);
    void doClose();
    void setErrorStatus(bool e);
    static std::vector<std::string> getAvailablePorts();

    std::shared_ptr<SerialImpl> pimpl;
};

#endif