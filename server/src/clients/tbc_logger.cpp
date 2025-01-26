#include "clients/tbc_logger.hpp"
#include "log.hpp"
#include <boost/json.hpp>
#include <chrono>
#include <functional>
#include <thread>

using namespace boost::json;

TBCLogger::TBCLogger(const std::string &broker_address, int port,
                     const std::string &topic,
                     boost::shared_ptr<NavigationState> const &nav_state)
    : broker_address("tcp://" + broker_address + ":" + std::to_string(port)),
      topic(topic), nav_state(nav_state) {

    // Create the client
    client = std::make_unique<mqtt::async_client>(broker_address,
                                                  "tum_boring_client");

    // Set connection options
    conn_opts.set_keep_alive_interval(20);
    conn_opts.set_clean_session(true);

    // Set callbacks
    client->set_connection_lost_handler(
        [this](const std::string &cause) { this->on_connection_lost(cause); });
}

void TBCLogger::run() {
    try {
        // Connect to the broker
        mqtt::token_ptr conn_token = client->connect(conn_opts);
        conn_token->wait();

        // Start the publishing thread
        std::thread thread([this]() {
            auto interval = std::chrono::milliseconds(1000);
            auto next = std::chrono::steady_clock::now() + interval;

            while (true) {
                std::this_thread::sleep_until(next);
                if (client->is_connected()) {
                    send(nav_state->current, nav_state->mining);
                } else {
                    LOG(error) << "MQTT Client not connected";
                    try {
                        client->connect(conn_opts)->wait();
                    } catch (const mqtt::exception &exc) {
                        LOG(error)
                            << "MQTT reconnection failed: " << exc.what();
                    }
                }
                next += interval;
            }
        });
        thread.detach();

    } catch (const mqtt::exception &exc) {
        LOG(error) << "MQTT Error: " << exc.what();
    }
}

void TBCLogger::send(IMUState &state, bool mining) {
    try {
        object json;
        json["team"] = "tum_boring";
        json["timestamp"] =
            std::chrono::duration_cast<std::chrono::seconds>(
                std::chrono::system_clock::now().time_since_epoch())
                .count();
        json["mining"] = mining;
        json["chainage"] = state.odometer_distance;
        json["easting"] = state.ahrs_x;
        json["northing"] = state.ahrs_y;
        json["elevation"] = state.ahrs_z;
        json["roll"] = state.roll;
        json["pitch"] = state.pitch;
        json["heading"] = state.heading;
        json["extra"] = {{"odometer", state.odometer_distance}};

        std::string msg = serialize(json);

        mqtt::message_ptr pubmsg = mqtt::make_message(topic, msg);
        pubmsg->set_qos(0); // QoS 0 (At most once)
        pubmsg->set_retained(false);

        client->publish(pubmsg)->wait();

    } catch (const mqtt::exception &exc) {
        LOG(error) << "MQTT Error during publish: " << exc.what();
    }
}

void TBCLogger::on_connection_lost(const std::string &cause) {
    LOG(error) << "Connection lost: " << cause;
    try {
        client->connect(conn_opts)->wait();
    } catch (const mqtt::exception &exc) {
        LOG(error) << "Reconnection failed: " << exc.what();
    }
}

// clang-format off
void TBCLogger::on_connection_failure(
    [[maybe_unused]] const mqtt::token &token) {
    // clang-format on
    LOG(error) << "Connection attempt failed";
}
