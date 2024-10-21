#include "clients/imu.hpp"
#include "utils.hpp"
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <thread>

IMU::IMU(boost::shared_ptr<NavigationState> const &nav_state,
         boost::shared_ptr<Odometer> const &odometer, Serial *antenna) {
    this->nav_state = nav_state;
    this->odometer = odometer;
    this->antenna = antenna;
}

void IMU::on_frame() {
    const auto nav = decoder.getLastNavData();
    if (nav.position.is_initialized()) {
        nav_state->on_frame(nav);
    } else {
        std::cerr << "Last nav frame received does not contain position"
                  << std::endl;
    }
}

void IMU::run() {
    imu_host = getenv_default("IMU_HOST", "192.168.36.160");
    nav_data_port = getenv_default("NAV_DATA_PORT", "8111");
    odometer_port = getenv_default("ODOMETER_PORT", "8112");
    antenna_port = getenv_default("GNSS_PORT", "8113");
    receive_nav_data();
    send_odometer_data();
    send_gnss_data();
}

void IMU::receive_nav_data() {
    nav_data_client = std::make_unique<TCP>(ioc, imu_host, nav_data_port);

    nav_data_client->setOnConnectCallback(
        [this]() { nav_state->set_imu_connection_status(1); });
    nav_data_client->setOnReceiveCallback(
        [this](const uint8_t *data, std::size_t length) {
            decoder.addNewData(data, length);
            while (decoder.parseNextFrame()) {
                std::cout << std::format("{:%FT%TZ}",
                                         std::chrono::system_clock::now()) +
                                 ": Received frame"
                          << std::endl;
                on_frame();
            }
        });
    nav_data_client->setOnDisconnectCallback(
        [this]() { nav_state->set_imu_connection_status(3); });

    nav_state->set_imu_connection_status(0);
    nav_data_client->connect();

    std::thread ioc_thread([this]() { ioc.run(); });
    ioc_thread.detach();
}

void IMU::send_odometer_data() {
    odometer_client = std::make_unique<TCP>(ioc, imu_host, odometer_port);
    odometer_client->connect();

    std::thread thread([this]() {
        auto [_, steps_last] = odometer->total_distance();
        auto interval = std::chrono::milliseconds(1000);
        auto next = std::chrono::steady_clock::now() + interval;

        while (true) {
            std::this_thread::sleep_until(next);

            auto [_, __, steps_total] = odometer->distance_since(steps_last);
            int steps_per_sec = (steps_total - steps_last);
            steps_last = steps_total;

            // Build NMEA Frame
            std::string c = (steps_per_sec >= 0) ? "+" : "";
            std::string sentence =
                "YDXDR,ODO,1," + c + std::to_string(steps_per_sec);
            std::string checksum = nmea_checksum(sentence);
            sentence = "$" + sentence + "*" + checksum + "\r\n";

            std::cout << "Odometer: " << sentence;
            odometer_client->send(sentence);

            next += interval;
        }
    });
    thread.detach();

    std::thread ioc_thread([this]() { ioc.run(); });
    ioc_thread.detach();
}

void IMU::send_gnss_data() {
    if (antenna == nullptr) {
        return;
    }
    antenna_client = std::make_unique<TCP>(ioc, imu_host, antenna_port);
    antenna_client->connect();

    std::thread thread([this] {
        antenna->setCallback([this](const char *data, size_t size) {
            std::string msg(data, size);
            if (msg.starts_with("$GNGGA") || msg.starts_with("$GNGST")) {
                std::cout << "Antenna: " << msg << std::endl;
                antenna_client->send(msg);
            }
        });
    });
    thread.detach();

    std::thread ioc_thread([this]() { ioc.run(); });
    ioc_thread.detach();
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
                std::cout << std::format("{:%FT%TZ}",
                                         std::chrono::system_clock::now()) +
                                 ": Received frame, sleeping 1 second"
                          << std::endl;
                auto [total_dist, _] = odometer->total_distance();
                std::cout << "Total odometer distance: " << total_dist << " m"
                          << std::endl;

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
