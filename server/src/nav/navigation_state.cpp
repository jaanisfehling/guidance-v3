#include "nav/navigation_state.hpp"
#include "log.hpp"
#include "nav/imu_state.hpp"

NavigationState::NavigationState(
    boost::shared_ptr<websocket_state> const &ws_state,
    std::shared_ptr<Database> const &database,
    std::shared_ptr<Odometer> const &odometer)
    : ws_state(ws_state), database(database), odometer(odometer) {
    current = database->read_last();
    start = database->read_start();
    if (start.is_null()) {
        LOG(info) << "No start position found in database";
    }
    target = database->read_target();
    if (target.is_null()) {
        LOG(info) << "No target position found in database";
    }
}

void NavigationState::on_frame(
    const ixblue_stdbin_decoder::Data::BinaryNav &nav) {
    std::lock_guard<std::mutex> l(nav_mutex);
    IMUState previous = current;
    current = IMUState(nav.position->latitude_deg, nav.position->longitude_deg,
                       nav.position->altitude_m,
                       nav.attitudeHeading->heading_deg, // 0 to 360
                       nav.attitudeHeading->roll_deg,    // -180 to 180
                       nav.attitudeHeading->pitch_deg,   // -90 to 90
                       nav.courseSpeedoverGround->speed_over_ground,
                       nav.attitudeHeadingDeviation->heading_stdDev_deg);

    if (start.is_null()) {
        LOG(info) << "Setting start position";
        start = current;
        database->write_start(start);
        return;
    }
    if (target.is_null()) {
        LOG(info) << "Setting target position to 100m ahead";
        target = IMUState(start, 100, 0, 0);
        database->write_target(target);
    }

    // INS
    ins();

    // AHRS
    if (!previous.is_null()) {
        dead_reckoning(previous);
    }

    ws_state->broadcast(state_update_message());
    database->write_imu_state(current);
}

void NavigationState::dead_reckoning(IMUState &previous) {
    auto [distance_since_previous_state, total_distance, total_steps] =
        odometer->distance_since(previous.odometer_steps);
    current.dead_reckoning(previous, distance_since_previous_state);
    current.set_ahrs_horizontal_deviation(start, target);
    current.offset_dead_reckoning(previous, distance_since_previous_state,
                                  start);
    current.set_ahrs_surface_distance_remaining(target);
    current.odometer_distance = total_distance;
    current.odometer_steps = total_steps;

    // Speed
    auto now = std::chrono::steady_clock::now();
    auto duration = now - last_update;
    last_update = now;
    current.ahrs_speed =
        distance_since_previous_state /
        std::chrono::duration<double, std::milli>(duration).count();
    LOG(info) << "Speed: " << current.ahrs_speed << " m/ms";
    if (std::isnan(current.ahrs_speed)) {
        current.ahrs_speed = 0.0;
    }
}

void NavigationState::ins() {
    current.set_ins_tunneled_distance(start);
    current.set_ins_remaining_distance(target);
    current.set_ins_horizontal_deviation(start, target);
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
    std::vector<IMUState> history = database->read_all();
    value jv = value_from(history);
    obj["history"] = jv;
    std::string json_str = serialize(obj);
    return json_str;
}

void NavigationState::reset() {
    std::lock_guard<std::mutex> l(nav_mutex);
    start = IMUState();
    current = IMUState();
    target = IMUState();
    database->delete_all();
    odometer->reset();
}

void NavigationState::correct_offset_ahrs_position(double x_diff, double y_diff,
                                                   double z_diff) {
    std::lock_guard<std::mutex> l(nav_mutex);
    current.offset_ahrs_x += x_diff;
    current.offset_ahrs_y += y_diff;
    current.offset_ahrs_z += z_diff;
    current.set_ahrs_surface_distance_remaining(target);
}
