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
#include <GeographicLib/Geodesic.hpp>

using boost::asio::ip::tcp;
using namespace GeographicLib;


void imu_client(boost::shared_ptr<shared_state> const& state) {
    State start;
    State target;
    std::list<State> history;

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
                    State current;
                    current.lat = nav.position->latitude_deg;
                    current.lon = nav.position->longitude_deg;
                    current.alt = nav.position->altitude_m;
                    current.heading = nav.attitudeHeading->heading_deg;
                    current.roll = nav.attitudeHeading->roll_deg;
                    current.pitch = nav.attitudeHeading->pitch_deg;
                    current.speed = nav.courseSpeedoverGround->speed_over_ground;

                    history.push_back(current);
                    if (start.isNull())
                    {
                        std::cout << "Setting start position\n";
                        current.distance = 0;
                        current.distance_remaining = 0;
                        start = current;
                    }
                    else
                    {
                        double distance;
                        double azi1;
                        double azi2;
                        Geodesic::WGS84().Inverse(start.lat, start.lon, current.lat, current.lon, distance, azi1, azi2);
                        current.distance = distance;
                        if (!target.isNull())
                        {
                            double distance_remaining;
                            double azi1_end;
                            double azi2_end;
                            Geodesic::WGS84().Inverse(current.lat, current.lon, target.lat, target.lon, distance_remaining, azi1_end, azi2_end);
                            current.distance_remaining = distance_remaining;
                        }
                        else
                        {
                            current.distance_remaining = -1;
                        }
                    }

                    state->send(current.toJSON());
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