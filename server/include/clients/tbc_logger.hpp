#ifndef TBC_LOGGER_HPP
#define TBC_LOGGER_HPP

#include "nav/imu_state.hpp"
#include "nav/navigation_state.hpp"
#include <memory>
#include <mqtt/async_client.h>
#include <string>

class TBCLogger {
  private:
    std::unique_ptr<mqtt::async_client> client;
    mqtt::connect_options conn_opts;
    std::string broker_address;
    std::string topic;
    boost::shared_ptr<NavigationState> const &nav_state;

    void send(IMUState &state, bool mining);
    void on_connection_lost(const std::string &cause);
    void on_connection_failure(const mqtt::token &token);

  public:
    TBCLogger(const std::string &broker_address, int port,
              const std::string &topic,
              boost::shared_ptr<NavigationState> const &nav_state);
    void run();
};

#endif