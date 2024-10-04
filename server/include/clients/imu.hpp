#ifndef IMU_HPP
#define IMU_HPP

#include "clients/antenna.hpp"
#include "clients/odometer.hpp"
#include "navigation_state.hpp"
#include "server/websocket_state.hpp"
#include <boost/asio.hpp>
#include <ixblue_stdbin_decoder/stdbin_decoder.h>

class IMU {
  public:
    IMU(boost::asio::io_context &io_context,
        boost::shared_ptr<NavigationState> const &nav_state,
        boost::shared_ptr<websocket_state> const &ws_state,
        boost::shared_ptr<Odometer> const &odometer,
        boost::shared_ptr<Antenna> const &antenna);

    void run();
    void mock_run(std::string);

  private:
    boost::asio::io_context &io_context;
    boost::shared_ptr<websocket_state> ws_state;
    boost::shared_ptr<NavigationState> nav_state;
    boost::shared_ptr<Odometer> odometer;
    boost::shared_ptr<Antenna> antenna;
    ixblue_stdbin_decoder::StdBinDecoder decoder;
    std::string imu_host;
    std::string nav_data_port;
    std::string odometer_port;
    std::string gnss_port;

    void receive_nav_data();
    void send_odometer_data();
    void send_gnss_data();
    void on_frame();
};

#endif