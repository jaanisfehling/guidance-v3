#ifndef IMU_CLIENT_HPP
#define IMU_CLIENT_HPP

#include "odometer.hpp"
#include "shared_state.hpp"
#include <ixblue_stdbin_decoder/stdbin_decoder.h>

class IMUClient {
  public:
    IMUClient(boost::shared_ptr<shared_state> const &state,
              boost::shared_ptr<Odometer> const &odometer);

    void run(std::string host, std::string port);
    void mock_run(std::string);

  private:
    boost::shared_ptr<shared_state> state;
    boost::shared_ptr<Odometer> odometer;
    ixblue_stdbin_decoder::StdBinDecoder decoder;

    void on_frame();
};

#endif