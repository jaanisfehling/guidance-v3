#ifndef NAVIGATION_STATE_HPP
#define NAVIGATION_STATE_HPP

#include "clients/db_client.hpp"
#include "imu_state.hpp"
#include "server/listener.hpp"
#include "server/websocket_state.hpp"
#include <boost/smart_ptr.hpp>
#include <string>

class NavigationState {
  private:
    boost::shared_ptr<websocket_state> ws_state;

  public:
    IMUState start;
    IMUState target;
    IMUState current;
    DBClient db_client;
    double target_tunnel_heading;
    // -1 = Uninstantiated, 0 = Connecting, 1 = Connected, 2 = Closing,
    // 3 = Closed, 4 = Mock
    int imu_connection_status = -1;
    int antenna_connection_status = -1;

    NavigationState(boost::shared_ptr<websocket_state> const &ws_state);
    void set_imu_connection_status(int status);
    std::string state_update_message();
    std::string imu_connection_status_message();
    std::string history_message();
};

#endif