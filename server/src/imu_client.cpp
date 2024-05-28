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

void imu_client(char* host, char* port, boost::shared_ptr<shared_state> const& state) {
    boost::asio::io_service io;
    tcp::resolver resolver(io);
    tcp::resolver::query query(tcp::v4(), host, port);
    tcp::resolver::iterator iterator = resolver.resolve(query);
    std::array<uint8_t, 9000> recvBuffer;
    ixblue_stdbin_decoder::StdBinDecoder decoder;

    while (true) {
        tcp::socket socket{io};
        std::cout << "Connecting to TCP server " << host << " on port " << port << '\n';
        state->set_imu_connection_status(0);

        try {
            boost::asio::connect(socket, iterator);
            state->set_imu_connection_status(1);
            std::cout << "Connected to the server." << std::endl;

            while (true) {
                const auto bytesRead = socket.read_some(boost::asio::buffer(recvBuffer));
                decoder.addNewData(recvBuffer.data(), bytesRead);
                while (decoder.parseNextFrame()) {
                    const auto nav = decoder.getLastNavData();
                    if (nav.position.is_initialized()) {
                        IMUState current;
                        current.lat = nav.position->latitude_deg;
                        current.lon = nav.position->longitude_deg;
                        current.alt = nav.position->altitude_m;
                        current.heading = nav.attitudeHeading->heading_deg;
                        current.roll = nav.attitudeHeading->roll_deg;
                        current.pitch = nav.attitudeHeading->pitch_deg;
                        current.speed = nav.courseSpeedoverGround->speed_over_ground;

                        if (state->start.is_null()) {
                            std::cout << "Setting start position\n";
                            current.distance = 0;
                            current.distance_remaining = 0;
                            state->start = current;
                        } else {
                            current.set_tunneled_distance(state->start);
                            if (state->target.is_null()) {
                                current.distance_remaining = -1;
                            } else {
                                current.set_remaining_distance(state->target);
                                if (state->target_tunnel_heading != 0.0) {
                                    current.set_horizontal_deviation(state->start, state->target_tunnel_heading);
                                }
                            }
                        }

                        state->send(current.to_json());
                        state->history.push_back(std::move(current));
                    } else {
                        std::cout << "Last nav frame received does not contain position\n";
                    }
                }
            }
        } catch (const boost::system::system_error& e) {
            std::cerr << "Connection error: " << e.what() << '\n';
        } catch (const std::runtime_error& e) {
            std::cerr << "Parser error: " << e.what() << '\n';
        }

        // If we reach here, the connection was lost or failed. Wait before retrying.
        state->set_imu_connection_status(3);
        std::cout << "Reconnecting in 5 seconds...\n";
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }
}
