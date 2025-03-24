#include "clients/imu.hpp"
#include "log.hpp"
#include "utils.hpp"
#include <fstream>
#include <functional>
#include <string>
#include <thread>

IMU::IMU(boost::shared_ptr<NavigationState> const &nav_state,
         std::shared_ptr<Odometer> const &odometer,
         std::shared_ptr<Serial> const &antenna)
    : nav_state(nav_state), odometer(odometer), antenna(antenna),
      last_log_status(std::chrono::steady_clock::now()),
      nav_frames_received_since_last_log_status(0),
      odometer_pulses_since_last_log_status(0),
      antenna_frames_received_since_last_log_status(0) {}

void IMU::on_frame() {
    const auto nav = decoder.getLastNavData();
    if (nav.position.is_initialized()) {
        nav_state->on_frame(nav);
    } else {
        LOG(error) << "Last nav frame received does not contain position";
        return;
    }

    nav_frames_received_since_last_log_status++;
    if (std::chrono::steady_clock::now() - last_log_status >
        std::chrono::seconds(5)) {
        log_status(nav);
        last_log_status = std::chrono::steady_clock::now();
        nav_frames_received_since_last_log_status = 0;
        odometer_pulses_since_last_log_status = 0;
        antenna_frames_received_since_last_log_status = 0;
    }
}

void IMU::run() {
    imu_host = getenv_default("IMU_HOST", "192.168.119.41");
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
            odometer_client->send(sentence);

            next += interval;
            odometer_pulses_since_last_log_status += steps_per_sec;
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

    antenna->setCallback([this](std::string &line) {
        if (line.starts_with("$GNGGA") || line.starts_with("$GNGST")) {
            antenna_client->send(line + "\r\n");
            antenna_frames_received_since_last_log_status++;
        }
    });

    std::thread ioc_thread([this]() { ioc.run(); });
    ioc_thread.detach();
}

void IMU::mock_run(std::string filepath) {
    std::thread thread([this, filepath]() {
        LOG(info) << "Mock run using file " + filepath;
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
            LOG(info) << "Mock run successfully finished";
            exit(0);
        } else {
            LOG(error) << "Failed to open file " << filepath;
            exit(1);
        }
    });
    thread.detach();
}

void IMU::log_status(ixblue_stdbin_decoder::Data::BinaryNav const &nav) {
    LOG(info) << "===========================================";
    LOG(info) << "Received " +
                     std::to_string(nav_frames_received_since_last_log_status) +
                     " frames since last update";
    LOG(info) << std::to_string(odometer_pulses_since_last_log_status) +
                     " odometer pulses since last update";
    LOG(info) << std::to_string(antenna_frames_received_since_last_log_status) +
                     " antenna frames since last update";
    LOG(info) << "FOG temp: " << nav.temperatures->mean_temp_fog;
    LOG(info) << "ACC temp: " << nav.temperatures->mean_temp_acc;
    LOG(info) << "Board temp: " << nav.temperatures->board_temperature;
    LOG(info) << "===========================================";
}