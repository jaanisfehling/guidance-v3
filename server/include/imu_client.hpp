#ifndef IMU_CLIENT_HPP
#define IMU_CLIENT_HPP

#include "shared_state.hpp"

void imu_client(char* host, char* port, boost::shared_ptr<shared_state> const& ws_state);

#endif