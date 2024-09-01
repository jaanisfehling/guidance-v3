#include "shared_state.hpp"
#include "db_client.hpp"
#include "websocket_session.hpp"
#include <boost/json.hpp>
#include <list>

using namespace boost::json;

shared_state::shared_state(std::string doc_root)
    : doc_root_(std::move(doc_root)) {
    double target_tunnel_heading;
    int imu_connection_status =
        -1; // -1 = Uninstantiated, 0 = Connecting, 1 = Connected, 2 = Closing,
            // 3 = Closed, 4 = Mock
}

void shared_state::set_imu_connection_status(int status) {
    imu_connection_status = status;
    broadcast(imu_connection_status_message());
}

std::string shared_state::imu_connection_status_message() {
    object json;
    json["action"] = "imu_connection_status";
    json["status"] = imu_connection_status;
    std::string jsonStr = serialize(json);
    return jsonStr;
}

std::string shared_state::history_message() {
    object obj;
    obj["action"] = "state_history";
    std::vector<IMUState> history = db_client.read_all();
    value jv = value_from(history);
    obj["history"] = jv;
    std::string json_str = serialize(obj);
    return json_str;
}

void shared_state::join(websocket_session *session) {
    std::lock_guard<std::mutex> lock(mutex_);
    sessions_.insert(session);
}

void shared_state::leave(websocket_session *session) {
    std::lock_guard<std::mutex> lock(mutex_);
    sessions_.erase(session);
}

// Broadcast a message to all websocket client sessions
void shared_state::broadcast(std::string message) {
    // Put the message in a shared pointer so we can re-use it for each client
    auto const ss = boost::make_shared<std::string const>(std::move(message));

    // Make a local list of all the weak pointers representing
    // the sessions, so we can do the actual sending without
    // holding the mutex:
    std::vector<boost::weak_ptr<websocket_session>> v;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        v.reserve(sessions_.size());
        for (auto p : sessions_)
            v.emplace_back(p->weak_from_this());
    }

    // For each session in our local list, try to acquire a strong
    // pointer. If successful, then send the message on that session.
    for (auto const &wp : v)
        if (auto sp = wp.lock())
            sp->send(ss);
}