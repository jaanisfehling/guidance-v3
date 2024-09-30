#include "clients/imu_client.hpp"
#include "imu_state.hpp"
#include <array>
#include <boost/asio.hpp>
#include <boost/json.hpp>
#include <chrono>
#include <format>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <string>

using boost::asio::ip::tcp;
using namespace boost::json;

IMUClient::IMUClient(boost::shared_ptr<NavigationState> const &nav_state,
                     boost::shared_ptr<websocket_state> const &ws_state,
                     boost::shared_ptr<Odometer> const &odometer)
    : nav_state(nav_state), ws_state(ws_state), odometer(odometer) {}

void IMUClient::on_frame() {
    const auto nav = decoder.getLastNavData();
    if (nav.position.is_initialized()) {
        IMUState previous = nav_state->current;
        nav_state->current =
            IMUState(nav.position->latitude_deg, nav.position->longitude_deg,
                     nav.position->altitude_m,
                     nav.attitudeHeading->heading_deg, // 0 to 360
                     nav.attitudeHeading->roll_deg,    // -180 to 180
                     nav.attitudeHeading->pitch_deg,   // -90 to 90
                     nav.courseSpeedoverGround->speed_over_ground,
                     nav.attitudeHeadingDeviation->heading_stdDev_deg);

        if (nav_state->start.is_null()) {
            std::cout << "Setting default start position\n";
            nav_state->start = nav_state->current;
        } else {
            // Dead reckoning
            if (!previous.is_null()) {
                odometer->state_update();
                nav_state->current.dead_reckoning(
                    previous, odometer->distance_since_previous_state,
                    nav_state->start);
                nav_state->current.set_ahrs_horizontal_deviation(
                    nav_state->start, odometer->total_distance());
                nav_state->current.ahrs_speed = odometer->speed;
            }

            nav_state->current.set_tunneled_distance(nav_state->start);
            if (nav_state->target.is_null()) {
                std::cout << "Setting default target position to 100m ahead\n";
                nav_state->target = IMUState(nav_state->start, 100,
                                             nav_state->start.heading, 0);
                nav_state->target_tunnel_heading =
                    nav_state->start.calculate_target_tunnel_heading(
                        nav_state->target);
            } else {
                nav_state->current.set_remaining_distance(nav_state->target);
                nav_state->current.set_horizontal_deviation(
                    nav_state->start, nav_state->target_tunnel_heading);
            }
        }

        std::string msg = nav_state->state_update_message();
        ws_state->broadcast(msg);
        nav_state->db_client.write_imu_state(nav_state->current);
    } else {
        std::cout << "Last nav frame received does not contain position\n";
    }
}

void IMUClient::run(std::string host, std::string port) {
    std::thread thread([this, host, port]() {
        boost::asio::io_service io;
        std::cout << "Resolving TCP server " << host << " on port " << port
                  << std::endl;
        tcp::resolver resolver(io);
        tcp::resolver::query query(tcp::v4(), host, port);
        tcp::resolver::iterator iterator = resolver.resolve(query);
        std::array<uint8_t, 9000> buffer;

        while (true) {
            tcp::socket socket{io};
            std::cout << "Connecting to IMU server " << host << " on port "
                      << port << std::endl;
            nav_state->set_imu_connection_status(0);

            try {
                boost::asio::connect(socket, iterator);
                nav_state->set_imu_connection_status(1);
                std::cout << "Successfully connected" << std::endl;

                while (true) {
                    const auto bytesRead =
                        socket.read_some(boost::asio::buffer(buffer));
                    decoder.addNewData(buffer.data(), bytesRead);
                    while (decoder.parseNextFrame()) {
                        on_frame();
                    }
                }
            } catch (const boost::system::system_error &e) {
                std::cerr << "Connection error: " << e.what() << '\n';
            } catch (const std::runtime_error &e) {
                std::cerr << "Parser error: " << e.what() << '\n';
            }

            // If we reach here, the connection was lost or failed. Wait before
            // retrying.
            nav_state->set_imu_connection_status(3);
            std::cout << "Reconnecting in 5 seconds...\n";
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    });
    thread.detach();
}

void IMUClient::mock_run(std::string filepath) {
    std::thread thread([this, filepath]() {
        std::cout << "Mock run using file " + filepath << std::endl;
        nav_state->set_imu_connection_status(4);

        std::ifstream file(filepath, std::ios::binary);
        if (file) {
            std::vector<uint8_t> buffer(std::istreambuf_iterator<char>(file),
                                        {});
            decoder.addNewData(buffer.data(), buffer.size());
            while (decoder.parseNextFrame()) {
                on_frame();
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
            std::cout << "Mock run successfully finished" << std::endl;
            exit(0);
        } else {
            std::cerr << "Failed to open file " << filepath << std::endl;
            exit(1);
        }
    });
    thread.detach();
}
