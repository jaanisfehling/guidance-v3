#ifndef IMU_HPP
#define IMU_HPP

#include "clients/odometer.hpp"
#include "clients/tcp.hpp"
#include "nav/navigation_state.hpp"
#include "serial.hpp"
#include "server/websocket_state.hpp"
#include <boost/asio.hpp>
#include <ixblue_stdbin_decoder/stdbin_decoder.h>

class IMU {
  public:
    IMU(boost::shared_ptr<NavigationState> const &nav_state,
        std::shared_ptr<Odometer> const &odometer,
        std::shared_ptr<Serial> const &antenna);

    void run();
    void mock_run(std::string);

  private:
    boost::asio::io_context ioc;
    boost::shared_ptr<NavigationState> nav_state;
    std::shared_ptr<Odometer> odometer;
    std::shared_ptr<Serial> antenna;
    ixblue_stdbin_decoder::StdBinDecoder decoder;
    std::string imu_host;
    std::string nav_data_port;
    std::string odometer_port;
    std::string antenna_port;
    std::unique_ptr<TCP> nav_data_client;
    std::unique_ptr<TCP> odometer_client;
    std::unique_ptr<TCP> antenna_client;
    std::chrono::steady_clock::time_point last_log_status;
    uint nav_frames_received_since_last_log_status;
    uint odometer_pulses_since_last_log_status;
    uint antenna_frames_received_since_last_log_status;

    void receive_nav_data();
    void send_odometer_data();
    void send_gnss_data();
    void on_frame();
    void log_status(ixblue_stdbin_decoder::Data::BinaryNav const &nav);
};

#endif