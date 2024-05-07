#include "imu_client.hpp"
#include <array>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <boost/asio.hpp>
#include <ixblue_stdbin_decoder/stdbin_decoder.h>
#include <boost/json.hpp>
#include <boost/json/src.hpp>

using boost::asio::ip::tcp;
using namespace boost::json;


void imu_client(boost::shared_ptr<shared_state> const& ws_state) {
    auto const address = "192.168.36.160";
    auto const port = "8111";

    boost::asio::io_service io;
    tcp::resolver resolver(io);
    tcp::resolver::query query(tcp::v4(), address, port);
    tcp::resolver::iterator iterator = resolver.resolve(query);
    std::cout << "Connecting to TCP server " << address << " on port " << port << '\n';
    tcp::socket socket{io};
    try
    {
        boost::asio::connect(socket, iterator);
    }
    catch(const boost::system::system_error& e)
    {
        std::cerr << "Failed to connect to the socket: " << e.what();
        return;
    }


    std::array<uint8_t, 9000> recvBuffer;
    ixblue_stdbin_decoder::StdBinDecoder decoder;
    try
    {
        while(true)
        {
            const auto bytesRead = socket.read_some(boost::asio::buffer(recvBuffer));
            decoder.addNewData(recvBuffer.data(), bytesRead);
            while(decoder.parseNextFrame())
            {
                const auto nav = decoder.getLastNavData();
                if(nav.position.is_initialized())
                {
                    boost::json::object json;
                    json["lat"] = nav.position->latitude_deg;
                    json["long"] = nav.position->longitude_deg;
                    json["alt"] = nav.position->altitude_m;
                    json["heading"] = nav.attitudeHeading->heading_deg;
                    json["roll"] = nav.attitudeHeading->roll_deg;
                    json["pitch"] = nav.attitudeHeading->pitch_deg;
                    json["speed"] = nav.courseSpeedoverGround->speed_over_ground;

                    std::string jsonStr = boost::json::serialize(json);
                    ws_state->send(jsonStr);
                }
                else
                {
                    std::cout << "Last nav frame received does not contain position\n";
                }
            }
        }
    }
    catch (const std::runtime_error& e)
    {
        std::cerr << "Parser error: " << e.what() << '\n';
        return;
    }
}