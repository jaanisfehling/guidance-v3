#ifndef LISTENER_HPP
#define LISTENER_HPP

#include "beast.hpp"
#include "navigation_state.hpp"
#include "net.hpp"
#include <boost/smart_ptr.hpp>
#include <memory>
#include <string>

// Forward declaration
class shared_state;
class NavigationState;

// Accepts incoming connections and launches the sessions
class listener : public boost::enable_shared_from_this<listener> {
    net::io_context &ioc_;
    tcp::acceptor acceptor_;
    boost::shared_ptr<shared_state> ws_state_;
    boost::shared_ptr<NavigationState> nav_state_;

    void fail(beast::error_code ec, char const *what);
    void on_accept(beast::error_code ec, tcp::socket socket);

  public:
    listener(net::io_context &ioc, tcp::endpoint endpoint,
             boost::shared_ptr<shared_state> const &ws_state,
             boost::shared_ptr<NavigationState> const &nav_state);

    // Start accepting incoming connections
    void run();
};

#endif