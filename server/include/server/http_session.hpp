#ifndef HTTP_SESSION_HPP
#define HTTP_SESSION_HPP

#include "nav/navigation_state.hpp"
#include "server/websocket_state.hpp"
#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/optional.hpp>
#include <boost/smart_ptr.hpp>
#include <cstdlib>
#include <memory>

using tcp = boost::asio::ip::tcp;
namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;

/** Represents an established HTTP connection
 */
class http_session : public boost::enable_shared_from_this<http_session> {
    beast::tcp_stream stream_;
    beast::flat_buffer buffer_;
    boost::shared_ptr<websocket_state> ws_state_;
    boost::shared_ptr<NavigationState> nav_state_;

    // The parser is stored in an optional container so we can
    // construct it from scratch it at the beginning of each new message.
    boost::optional<http::request_parser<http::string_body>> parser_;

    struct send_lambda;

    void fail(beast::error_code ec, char const *what);
    void do_read();
    void on_read(beast::error_code ec, std::size_t);
    void on_write(beast::error_code ec, std::size_t, bool close);

  public:
    http_session(tcp::socket &&socket,
                 boost::shared_ptr<websocket_state> const &ws_state,
                 boost::shared_ptr<NavigationState> const &nav_state);

    void run();
};

#endif