#ifndef IMU_CLIENT_HPP
#define IMU_CLIENT_HPP

#include "clients/odometer.hpp"
#include "navigation_state.hpp"
#include "server/websocket_state.hpp"
#include <ixblue_stdbin_decoder/stdbin_decoder.h>

class IMUClient {
  public:
    IMUClient(boost::shared_ptr<NavigationState> const &nav_state,
              boost::shared_ptr<websocket_state> const &ws_state,
              boost::shared_ptr<Odometer> const &odometer);

    void run(std::string host, std::string port);
    void mock_run(std::string);

  private:
    boost::shared_ptr<websocket_state> ws_state;
    boost::shared_ptr<NavigationState> nav_state;
    boost::shared_ptr<Odometer> odometer;
    ixblue_stdbin_decoder::StdBinDecoder decoder;

    void on_frame();
};

#endif