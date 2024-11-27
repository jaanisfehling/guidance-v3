#ifndef WEBSOCKET_SESSION_HPP
#define WEBSOCKET_SESSION_HPP

#include "nav/navigation_state.hpp"
#include "clients/odometer.hpp"
#include "server/websocket_state.hpp"
#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;

// Forward declaration
class websocket_state;

/** Represents an active WebSocket connection to the server
 */
class websocket_session
    : public boost::enable_shared_from_this<websocket_session> {
    beast::flat_buffer buffer_;
    websocket::stream<beast::tcp_stream> ws_;
    boost::shared_ptr<websocket_state> ws_state_;
    boost::shared_ptr<NavigationState> nav_state_;
    boost::shared_ptr<Odometer> odometer_;
    std::vector<boost::shared_ptr<std::string const>> queue_;

    void fail(beast::error_code ec, char const *what);
    void on_accept(beast::error_code ec);
    void on_read(beast::error_code ec, std::size_t bytes_transferred);
    void on_write(beast::error_code ec, std::size_t bytes_transferred);

  public:
    websocket_session(tcp::socket &&socket,
                      boost::shared_ptr<websocket_state> const &ws_state,
                      boost::shared_ptr<NavigationState> const &nav_state);

    ~websocket_session();

    template <class Body, class Allocator>
    void run(http::request<Body, http::basic_fields<Allocator>> req);

    // Send a message
    void send(boost::shared_ptr<std::string const> const &ss);

  private:
    void on_send(boost::shared_ptr<std::string const> const &ss);
};

template <class Body, class Allocator>
void websocket_session::run(
    http::request<Body, http::basic_fields<Allocator>> req) {
    // Set suggested timeout settings for the websocket
    ws_.set_option(
        websocket::stream_base::timeout::suggested(beast::role_type::server));

    // Set a decorator to change the Server of the handshake
    ws_.set_option(
        websocket::stream_base::decorator([](websocket::response_type &res) {
            res.set(http::field::server,
                    std::string(BOOST_BEAST_VERSION_STRING) +
                        " websocket-chat-multi");
        }));

    // Accept the websocket handshake
    ws_.async_accept(req,
                     beast::bind_front_handler(&websocket_session::on_accept,
                                               shared_from_this()));
}

#endif