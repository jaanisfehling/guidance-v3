#ifndef NAVIGATION_STATE_HPP
#define NAVIGATION_STATE_HPP

#include "clients/db_client.hpp"
#include "clients/odometer.hpp"
#include "imu_state.hpp"
#include "server/listener.hpp"
#include "server/websocket_state.hpp"
#include <boost/smart_ptr.hpp>
#include <chrono>
#include <ixblue_stdbin_decoder/stdbin_decoder.h>
#include <string>

class NavigationState {
  private:
    boost::shared_ptr<websocket_state> ws_state;
    boost::shared_ptr<Odometer> odometer;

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
    // Dead Reckoning
    int total_steps_on_previous_state = 0;
    std::chrono::steady_clock::time_point last_update;

    NavigationState(boost::shared_ptr<websocket_state> const &ws_state,
                    boost::shared_ptr<Odometer> const &odometer);
    void on_frame(ixblue_stdbin_decoder::Data::BinaryNav nav);
    void dead_reckoning(IMUState &previous);
    void ins();
    void set_imu_connection_status(int status);
    std::string state_update_message();
    std::string imu_connection_status_message();
    std::string history_message();
};

#endif