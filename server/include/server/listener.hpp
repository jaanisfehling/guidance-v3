#ifndef LISTENER_HPP
#define LISTENER_HPP

#include "nav/navigation_state.hpp"
#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/smart_ptr.hpp>
#include <memory>
#include <string>

using tcp = boost::asio::ip::tcp;
namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;

// Forward declaration
class websocket_state;
class NavigationState;

// Accepts incoming connections and launches the sessions
class listener : public boost::enable_shared_from_this<listener> {
    boost::asio::io_context &ioc_;
    tcp::acceptor acceptor_;
    boost::shared_ptr<websocket_state> ws_state_;
    boost::shared_ptr<NavigationState> nav_state_;

    void fail(beast::error_code ec, char const *what);
    void on_accept(beast::error_code ec, tcp::socket socket);

  public:
    listener(boost::asio::io_context &ioc, tcp::endpoint endpoint,
             boost::shared_ptr<websocket_state> const &ws_state,
             boost::shared_ptr<NavigationState> const &nav_state);

    // Start accepting incoming connections
    void run();
};

#endif