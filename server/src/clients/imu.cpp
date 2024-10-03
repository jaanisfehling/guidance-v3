#include "clients/imu.hpp"
#include "imu_state.hpp"
#include "utils.hpp"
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

IMU::IMU(boost::shared_ptr<NavigationState> const &nav_state,
         boost::shared_ptr<websocket_state> const &ws_state,
         boost::shared_ptr<Odometer> const &odometer,
         boost::shared_ptr<Antenna> const &antenna) {
    this->nav_state = nav_state;
    this->ws_state = ws_state;
    this->odometer = odometer;
    this->antenna = antenna;
    imu_host = getenv_default("IMU_HOST", "192.168.36.160");
    nav_data_port = getenv_default("NAV_DATA_PORT", "8111");
    odometer_port = getenv_default("ODOMETER_PORT", "8112");
    gnss_port = getenv_default("GNSS_PORT", "8113");
}

void IMU::on_frame() {
    const auto nav = decoder.getLastNavData();
    if (nav.position.is_initialized()) {
        nav_state->on_frame(nav);
    } else {
        std::cout << "Last nav frame received does not contain position\n";
    }
}

void IMU::run() {
    receive_nav_data();
    send_odometer();
    send_gnss();
}

void IMU::receive_nav_data() {
    std::thread thread([this]() {
        boost::asio::io_service io;
        std::cout << "Resolving TCP server " << imu_host << " on port "
                  << nav_data_port << std::endl;
        tcp::resolver resolver(io);
        tcp::resolver::query query(tcp::v4(), imu_host, nav_data_port);
        tcp::resolver::iterator iterator = resolver.resolve(query);
        std::array<uint8_t, 9000> buffer;

        while (true) {
            tcp::socket socket{io};
            std::cout << "Connecting to IMU server " << imu_host << " on port "
                      << nav_data_port << std::endl;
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

            nav_state->set_imu_connection_status(3);
            std::cout << "Reconnecting to IMU in 5 seconds...\n";
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    });
    thread.detach();
}

void IMU::mock_run(std::string filepath) {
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
