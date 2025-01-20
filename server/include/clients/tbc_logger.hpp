#ifndef TBC_LOGGER_HPP
#define TBC_LOGGER_HPP

#include "nav/imu_state.hpp"
#include "nav/navigation_state.hpp"
#include <async_mqtt/all.hpp>
#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <string>

namespace am = async_mqtt;

using client_t = am::client<am::protocol_version::v5, am::protocol::mqtt>;

class TBCLogger {
  private:
    boost::asio::io_context ioc;
    async_mqtt5::mqtt_client<boost::asio::ip::tcp::socket> client;
    std::string broker_address;
    int port;
    std::string topic;
    boost::shared_ptr<NavigationState> const &nav_state;

    void send(IMUState &state, bool mining);

  public:
    TBCLogger(const std::string &broker_address, int port,
              const std::string &topic,
              boost::shared_ptr<NavigationState> const &nav_state);
    void run();
};

#endif