#include "navigation_state.hpp"
#include "imu_state.hpp"
#include <iostream>

NavigationState::NavigationState(
    boost::shared_ptr<websocket_state> const &ws_state,
    boost::shared_ptr<Odometer> const &odometer)
    : ws_state(ws_state), odometer(odometer) {}

void NavigationState::on_frame(ixblue_stdbin_decoder::Data::BinaryNav nav) {
    IMUState previous = current;
    current = IMUState(nav.position->latitude_deg, nav.position->longitude_deg,
                       nav.position->altitude_m,
                       nav.attitudeHeading->heading_deg, // 0 to 360
                       nav.attitudeHeading->roll_deg,    // -180 to 180
                       nav.attitudeHeading->pitch_deg,   // -90 to 90
                       nav.courseSpeedoverGround->speed_over_ground,
                       nav.attitudeHeadingDeviation->heading_stdDev_deg);

    if (start.is_null()) {
        std::cout << "Setting default start position\n";
        start = current;
    } else {
        // AHRS/Dead reckoning
        if (!previous.is_null() && !target.is_null()) {
            dead_reckoning(previous);
        }
        ins(previous);
    }

    std::string msg = state_update_message();
    ws_state->broadcast(msg);
    database.write_imu_state(current);
}

void NavigationState::dead_reckoning(IMUState &previous) {
    auto [distance_since_previous_state, total_distance, total_steps] =
        odometer->distance_since(total_steps_on_previous_state);
    current.dead_reckoning(previous, distance_since_previous_state, start);
    total_steps_on_previous_state = total_steps;

    current.set_ahrs_horizontal_deviation(target, previous,
                                          distance_since_previous_state);

    auto now = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
        now - last_update);
    last_update = now;
    current.ahrs_speed =
        distance_since_previous_state /
        std::chrono::duration_cast<std::chrono::seconds>(duration)
            .count(); // m/s
}

void NavigationState::ins(IMUState &previous) {
    current.set_tunneled_distance(start);
    if (target.is_null()) {
        std::cout << "Setting default target position to 100m ahead\n";
        // calling : IMUState(IMUState &start, double distance, double
        // azimuth,double depth) azimuth= rad(90-heading)
        double start_azimuth = (90 - start.heading) * (M_PI / 180);
        target = IMUState(start, 100, start_azimuth, 0);
        // the optimal heading
        target_tunnel_heading =
            previous.calculate_target_tunnel_heading(target);
    } else {
        current.set_remaining_distance(target);
        target_tunnel_heading =
            previous.calculate_target_tunnel_heading(target);
        // h dev from the optimal point that could be reached
        current.set_horizontal_deviation(previous, target_tunnel_heading);
    }
}

void NavigationState::set_imu_connection_status(int status) {
    imu_connection_status = status;
    ws_state->broadcast(imu_connection_status_message());
}

std::string NavigationState::state_update_message() {
    object jo = value_from(current).as_object();
    jo["action"] = "state_update";
    std::string json_str = serialize(jo);
    return json_str;
}

std::string NavigationState::imu_connection_status_message() {
    object json;
    json["action"] = "imu_connection_status";
    json["status"] = imu_connection_status;
    std::string jsonStr = serialize(json);
    return jsonStr;
}

std::string NavigationState::history_message() {
    object obj;
    obj["action"] = "state_history";
    std::vector<IMUState> history = database.read_all();
    value jv = value_from(history);
    obj["history"] = jv;
    std::string json_str = serialize(obj);
    return json_str;
}
