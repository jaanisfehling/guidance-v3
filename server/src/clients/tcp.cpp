#include "clients/tcp.hpp"
#include "log.hpp"
#include <chrono>

TCP::TCP(boost::asio::io_context &io_context, const std::string host,
         const std::string port)
    : socket_(io_context), resolver_(io_context), reconnect_timer_(io_context),
      host_(host), port_(port) {}

void TCP::connect() { doConnect(); }

void TCP::doConnect() {
    LOG(info) << "(" + host_ + ", " + port_ + ") " + "Connecting to server";
    auto endpoints = resolver_.resolve(host_, port_);
    boost::asio::async_connect(socket_, endpoints,
                               [this](boost::system::error_code ec,
                                      const boost::asio::ip::tcp::endpoint &) {
                                   if (!ec) {
                                       LOG(info) << "(" + host_ + ", " + port_ +
                                                        ") " +
                                                        "Connected to server ";
                                       connected_ = true;
                                       if (on_connect_callback_) {
                                           on_connect_callback_();
                                       }
                                       doRead();
                                   } else {
                                       LOG(error)
                                           << "(" + host_ + ", " + port_ +
                                                  ") " + "Connect failed: "
                                           << ec.message();
                                       connected_ = false;
                                       if (on_disconnect_callback_) {
                                           on_disconnect_callback_();
                                       }
                                       scheduleReconnect();
                                   }
                               });
}

void TCP::send(const std::string &message) {
    if (!connected_) {
        return;
    }
    boost::asio::async_write(
        socket_, boost::asio::buffer(message),
        [this](boost::system::error_code ec, std::size_t /*length*/) {
            if (ec) {
                LOG(error) << "(" + host_ + ", " + port_ + ") " +
                                  "Send failed: "
                           << ec.message();
                connected_ = false;
                if (on_disconnect_callback_) {
                    on_disconnect_callback_();
                }
                scheduleReconnect();
            }
        });
}

void TCP::setOnReceiveCallback(
    std::function<void(const uint8_t *, std::size_t)> callback) {
    on_receive_callback_ = std::move(callback);
}

void TCP::setOnConnectCallback(std::function<void()> callback) {
    on_connect_callback_ = std::move(callback);
}

void TCP::setOnDisconnectCallback(std::function<void()> callback) {
    on_disconnect_callback_ = std::move(callback);
}

void TCP::doRead() {
    socket_.async_read_some(
        boost::asio::buffer(receive_buffer_),
        [this](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                if (on_receive_callback_) {
                    on_receive_callback_(receive_buffer_.data(), length);
                }
                doRead(); // Continue reading
            } else {
                LOG(error) << "(" + host_ + ", " + port_ + ") " +
                                  "Read failed: "
                           << ec.message();
                connected_ = false;
                if (on_disconnect_callback_) {
                    on_disconnect_callback_();
                }
                scheduleReconnect();
            }
        });
}

void TCP::scheduleReconnect() {
    reconnect_timer_.expires_after(std::chrono::seconds(5));
    reconnect_timer_.async_wait([this](const boost::system::error_code &ec) {
        if (!ec) {
            LOG(info) << "(" + host_ + ", " + port_ + ") " +
                             "Attempting to reconnect...";
            socket_.close();
            doConnect();
        }
    });
}