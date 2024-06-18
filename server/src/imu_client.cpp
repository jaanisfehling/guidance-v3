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
#include <boost/json.hpp>
#include <ixblue_stdbin_decoder/stdbin_decoder.h>

using boost::asio::ip::tcp;
using namespace boost::json;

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
            std::cout << "Connected to the server" << std::endl;

            while (true) {
                const auto bytesRead = socket.read_some(boost::asio::buffer(recvBuffer));
                decoder.addNewData(recvBuffer.data(), bytesRead);
                while (decoder.parseNextFrame()) {
                    const auto nav = decoder.getLastNavData();
                    if (nav.position.is_initialized()) {
                        state->current.lat = nav.position->latitude_deg;
                        state->current.lon = nav.position->longitude_deg;
                        state->current.alt = nav.position->altitude_m;
                        state->current.heading = nav.attitudeHeading->heading_deg;
                        state->current.roll = nav.attitudeHeading->roll_deg;
                        state->current.pitch = nav.attitudeHeading->pitch_deg;
                        state->current.speed = nav.courseSpeedoverGround->speed_over_ground;

                        if (state->start.is_null()) {
                            std::cout << "Setting default start position\n";
                            state->current.distance = 0;
                            state->current.distance_remaining = 0;
                            state->start = state->current;
                        }
                        else {
                            state->current.set_tunneled_distance(state->start);
                            if (state->target.is_null()) {
                                std::cout << "Setting default target position to 10m ahead\n";
                                state->target = IMUState(state->start, 10, state->start.heading, 0);
                                state->target_tunnel_heading = state->start.calculate_target_tunnel_heading(state->target);
                            } 
                            else {
                                state->current.set_remaining_distance(state->target);
                                state->current.set_horizontal_deviation(state->start, state->target_tunnel_heading);
                            }
                        }

                        object jo = value_from(state->current).as_object();
                        jo["action"] = "state_update";
                        std::string json_str = serialize(jo);
                        state->broadcast(json_str);
                        state->db_client.write_imu_state(state->current);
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
