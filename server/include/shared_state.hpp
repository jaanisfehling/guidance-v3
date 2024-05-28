#ifndef SHARED_STATE_HPP
#define SHARED_STATE_HPP

#include "imu_state.hpp"
#include <boost/smart_ptr.hpp>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_set>
#include <list>

// Forward declaration
class websocket_session;

// Represents the shared server state
class shared_state
{
    // This mutex synchronizes all access to sessions_
    std::mutex mutex_;

    // Keep a list of all the connected clients
    std::unordered_set<websocket_session*> sessions_;

    int imu_connection_status;

public:
    IMUState start;
    IMUState target;
    std::list<IMUState> history;
    double target_tunnel_heading;

    void set_imu_connection_status(int status);
    std::string imu_connection_status_message();

    explicit
    shared_state();

    void join  (websocket_session* session);
    void leave (websocket_session* session);
    void send  (std::string message);
};

#endif