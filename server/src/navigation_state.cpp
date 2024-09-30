#include "navigation_state.hpp"

NavigationState::NavigationState(
    boost::shared_ptr<shared_state> const &websocket_state)
    : websocket_state(websocket_state) {}

void NavigationState::set_imu_connection_status(int status) {
    imu_connection_status = status;
    websocket_state->broadcast(imu_connection_status_message());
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
    std::vector<IMUState> history = db_client.read_all();
    value jv = value_from(history);
    obj["history"] = jv;
    std::string json_str = serialize(obj);
    return json_str;
}