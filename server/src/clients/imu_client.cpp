#include "clients/imu_client.hpp"
#include "imu_state.hpp"
#include <array>
#include <boost/asio.hpp>
#include <boost/json.hpp>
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
                     boost::shared_ptr<websocket_state> const &ws_state)
    : nav_state(nav_state), ws_state(ws_state) {}

void IMUClient::on_frame() {
    const auto nav = decoder.getLastNavData();
    if (nav.position.is_initialized()) {
        nav_state->on_frame(nav);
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
