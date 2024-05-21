#include "imu_client.hpp"
#include "imu_state.hpp"
#include <array>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <list>
#include <boost/asio.hpp>
#include <ixblue_stdbin_decoder/stdbin_decoder.h>

using boost::asio::ip::tcp;

void imu_client(boost::shared_ptr<shared_state> const& state) {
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
                    IMUState current;
                    current.lat = nav.position->latitude_deg;
                    current.lon = nav.position->longitude_deg;
                    current.alt = nav.position->altitude_m;
                    current.heading = nav.attitudeHeading->heading_deg;
                    current.roll = nav.attitudeHeading->roll_deg;
                    current.pitch = nav.attitudeHeading->pitch_deg;
                    current.speed = nav.courseSpeedoverGround->speed_over_ground;

                    state->history.push_back(current);
                    if (state->start.is_null())
                    {
                        std::cout << "Setting start position\n";
                        current.distance = 0;
                        current.distance_remaining = 0;
                        state->start = current;
                    }
                    else
                    {
                        current.set_tunneled_distance(state->start);
                        if (!state->target.is_null())
                        {
                            current.set_remaining_distance(state->target);
                            if (state->target_tunnel_heading != 0.0)
                                current.set_horizontal_deviation(state->start, state->target_tunnel_heading);
                        }
                        else
                        {
                            current.distance_remaining = -1;
                        }
                    }

                    state->send(current.to_json());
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