#include "clients/tbc_logger.hpp"
#include "log.hpp"
#include <boost/asio/detached.hpp>
#include <boost/json.hpp>
#include <chrono>
#include <thread>

using namespace boost::json;

TBCLogger::TBCLogger(const std::string &broker_address, int port,
                     const std::string &topic,
                     boost::shared_ptr<NavigationState> const &nav_state)
    : client(ioc), broker_address(broker_address), port(port), topic(topic),
      nav_state(nav_state) {}

void TBCLogger::run() {
    client.brokers(broker_address, port).async_run(boost::asio::detached);
    std::thread thread([this]() {
        auto interval = std::chrono::milliseconds(1000);
        auto next = std::chrono::steady_clock::now() + interval;

        while (true) {
            std::this_thread::sleep_until(next);
            send(nav_state->current, nav_state->mining);
            next += interval;
        }
    });
    thread.detach();

    std::thread ioc_thread([this]() { ioc.run(); });
    ioc_thread.detach();
}

void TBCLogger::send(IMUState &state, bool mining) {
    object json;
    json["team"] = "tum_boring";
    json["timestamp"] = std::chrono::duration_cast<std::chrono::seconds>(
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

    client.async_publish<async_mqtt5::qos_e::at_most_once>(
        topic, msg, async_mqtt5::retain_e::no, async_mqtt5::publish_props{},
        [this](async_mqtt5::error_code ec) {
            LOG(error) << "MQTT Error: " + ec.message();
        });
}