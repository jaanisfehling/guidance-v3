#ifndef SHARED_STATE_HPP
#define SHARED_STATE_HPP

#include "imu_state.hpp"
#include "db_client.hpp"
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
    std::string const doc_root_;

    // This mutex synchronizes all access to sessions_
    std::mutex mutex_;

    // Keep a list of all the connected clients
    std::unordered_set<websocket_session*> sessions_;

    int imu_connection_status;

public:
    IMUState start;
    IMUState target;
    IMUState current;
    double target_tunnel_heading;

    DBClient db_client;

    void set_imu_connection_status(int status);
    std::string imu_connection_status_message();
    std::string history_message();

    explicit
    shared_state(std::string doc_root);

    std::string const&
    doc_root() const noexcept
    {
        return doc_root_;
    }

    void join(websocket_session* session);
    void leave(websocket_session* session);
    void broadcast(std::string message);
};

#endif