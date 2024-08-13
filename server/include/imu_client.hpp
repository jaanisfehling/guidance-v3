#ifndef IMU_CLIENT_HPP
#define IMU_CLIENT_HPP

#include "shared_state.hpp"
#include <ixblue_stdbin_decoder/stdbin_decoder.h>

class IMUClient {
    public:
        IMUClient(boost::shared_ptr<shared_state> const& ws_state);

        void run(char* host, char* port);
        void mock_run(std::string);

    private:
        ixblue_stdbin_decoder::StdBinDecoder decoder;
        boost::shared_ptr<shared_state> state;

        void parse(std::__1::array<uint8_t, 9000UL> recvBuffer, size_t bytesRead);
};

#endif