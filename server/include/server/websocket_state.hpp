#ifndef WEBSOCKET_STATE_HPP
#define WEBSOCKET_STATE_HPP

#include "clients/database.hpp"
#include "nav/imu_state.hpp"
#include <boost/smart_ptr.hpp>
#include <list>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_set>

// Forward declaration
class websocket_session;

// Represents the shared server state
class websocket_state {
  private:
    std::string const doc_root_;

    // This mutex synchronizes all access to sessions_
    std::mutex mutex_;

    // Keep a list of all the connected clients
    std::unordered_set<websocket_session *> sessions_;

  public:
    explicit websocket_state(std::string doc_root);

    std::string const &doc_root() const noexcept { return doc_root_; }

    void join(websocket_session *session);
    void leave(websocket_session *session);
    void broadcast(std::string message);
};

#endif