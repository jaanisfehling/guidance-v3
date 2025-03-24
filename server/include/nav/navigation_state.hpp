#ifndef NAVIGATION_STATE_HPP
#define NAVIGATION_STATE_HPP

#include "clients/database.hpp"
#include "clients/odometer.hpp"
#include "nav/imu_state.hpp"
#include "server/listener.hpp"
#include "server/websocket_state.hpp"
#include <boost/smart_ptr.hpp>
#include <chrono>
#include <ixblue_stdbin_decoder/stdbin_decoder.h>
#include <mutex>
#include <string>

class NavigationState {
  private:
    boost::shared_ptr<websocket_state> ws_state;
    std::shared_ptr<Database> database;
    std::mutex nav_mutex;

  public:
    std::shared_ptr<Odometer> odometer;
    IMUState start;
    IMUState target;
    IMUState current;
    // -1 = Uninstantiated, 0 = Connecting, 1 = Connected, 2 = Closing,
    // 3 = Closed, 4 = Mock
    int imu_connection_status = -1;
    std::chrono::steady_clock::time_point last_update;
    bool mining = false;

    NavigationState(boost::shared_ptr<websocket_state> const &ws_state,
                    std::shared_ptr<Database> const &database,
                    std::shared_ptr<Odometer> const &odometer);
    void on_frame(const ixblue_stdbin_decoder::Data::BinaryNav &nav);
    void dead_reckoning(IMUState &previous);
    void ins();
    void set_imu_connection_status(int status);
    std::string state_update_message();
    std::string imu_connection_status_message();
    std::string history_message();
    void reset();
    void correct_offset_ahrs_position(double x_diff, double y_diff,
                                      double z_diff);
};

#endif