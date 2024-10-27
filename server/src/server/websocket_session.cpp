#include "server/websocket_session.hpp"
#include "imu_state.hpp"
#include <boost/json.hpp>
#include <iostream>

using namespace boost::json;

websocket_session::websocket_session(
    tcp::socket &&socket, boost::shared_ptr<websocket_state> const &ws_state,
    boost::shared_ptr<NavigationState> const &nav_state)
    : ws_(std::move(socket)), ws_state_(ws_state), nav_state_(nav_state) {}

websocket_session::~websocket_session() {
    // Remove this session from the list of active sessions
    ws_state_->leave(this);
}

void websocket_session::fail(beast::error_code ec, char const *what) {
    // Don't report these
    if (ec == boost::asio::error::operation_aborted ||
        ec == websocket::error::closed)
        return;

    std::cerr << what << ": " << ec.message() << "\n";
}

void websocket_session::on_accept(beast::error_code ec) {
    // Handle the error, if any
    if (ec)
        return fail(ec, "accept");

    // Add this session to the list of active sessions
    ws_state_->join(this);

    // Read a message
    ws_.async_read(buffer_,
                   beast::bind_front_handler(&websocket_session::on_read,
                                             shared_from_this()));

    // Send the IMU connection status
    std::string status_msg = nav_state_->imu_connection_status_message();
    auto status_ptr =
        boost::make_shared<std::string const>(std::move(status_msg));
    send(status_ptr);

    // Send the state history
    std::string history_msg = nav_state_->history_message();
    auto history_ptr =
        boost::make_shared<std::string const>(std::move(history_msg));
    send(history_ptr);
}

void websocket_session::on_read(beast::error_code ec, std::size_t) {
    // Handle the error, if any
    if (ec)
        return fail(ec, "read");

    std::string msg = beast::buffers_to_string(buffer_.data());
    std::cout << "Received: " + msg + "\n";
    std::cout.flush();

    value jv = parse(msg);

    if (jv.at("action").as_string() == "reset") {
        // Set last state to the new start state
        nav_state_->start = nav_state_->database.read_last();
        nav_state_->database.delete_all(nav_state_->start);

        // Log new start
        std::string json_str = serialize(value_from(nav_state_->start));
        std::cout << "Start set to: " + json_str + "\n";
        std::cout.flush();

        // Broadcast new history
        std::string msg = nav_state_->history_message();
        ws_state_->broadcast(msg);

        // Calculate new target tunnel heading
        if (!nav_state_->target.is_null())
            nav_state_->target_tunnel_heading =
                nav_state_->start.calculate_ins_target_tunnel_heading(
                    nav_state_->target);

    } else if (jv.at("action").as_string() == "set_target") {
        // Calculate new target state
        nav_state_->target =
            IMUState(nav_state_->start, jv.at("distance").as_int64(),
                     jv.at("azimuth").as_int64(), jv.at("depth").as_int64());

        // Log new target
        std::string json_str = serialize(value_from(nav_state_->target));
        std::cout << "Target set to: " + json_str + "\n";
        std::cout.flush();

        // Calculate new target tunnel heading
        nav_state_->target_tunnel_heading =
            nav_state_->start.calculate_ins_target_tunnel_heading(
                nav_state_->target);
    }

    // Clear the buffer
    buffer_.consume(buffer_.size());

    // Read another message
    ws_.async_read(buffer_,
                   beast::bind_front_handler(&websocket_session::on_read,
                                             shared_from_this()));
}

void websocket_session::send(boost::shared_ptr<std::string const> const &ss) {
    // Post our work to the strand, this ensures
    // that the members of `this` will not be
    // accessed concurrently.

    boost::asio::post(ws_.get_executor(),
                      beast::bind_front_handler(&websocket_session::on_send,
                                                shared_from_this(), ss));
}

void websocket_session::on_send(
    boost::shared_ptr<std::string const> const &ss) {
    // Always add to queue
    queue_.push_back(ss);

    // Are we already writing?
    if (queue_.size() > 1)
        return;

    // We are not currently writing, so send this immediately
    ws_.async_write(boost::asio::buffer(*queue_.front()),
                    beast::bind_front_handler(&websocket_session::on_write,
                                              shared_from_this()));
}

void websocket_session::on_write(beast::error_code ec, std::size_t) {
    // Handle the error, if any
    if (ec)
        return fail(ec, "write");

    // Remove the string from the queue
    queue_.erase(queue_.begin());

    // Send the next message if any
    if (!queue_.empty())
        ws_.async_write(boost::asio::buffer(*queue_.front()),
                        beast::bind_front_handler(&websocket_session::on_write,
                                                  shared_from_this()));
}
