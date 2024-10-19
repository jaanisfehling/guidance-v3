#ifndef TCP_HPP
#define TCP_HPP

#include <atomic>
#include <boost/asio.hpp>
#include <functional>
#include <string>

class TCP {
  public:
    TCP(boost::asio::io_context &io_context, const std::string host,
        const std::string port);

    void connect();
    void send(const std::string &message);
    void setOnReceiveCallback(
        std::function<void(const uint8_t *data, std::size_t length)> callback);
    void setOnConnectCallback(std::function<void()> callback);
    void setOnDisconnectCallback(std::function<void()> callback);

  private:
    boost::asio::io_context &io_context_;
    boost::asio::ip::tcp::socket socket_;
    boost::asio::ip::tcp::resolver resolver_;
    boost::asio::steady_timer reconnect_timer_;
    std::string host_;
    std::string port_;
    std::array<uint8_t, 9000> receive_buffer_;
    std::function<void(const uint8_t *, std::size_t)> on_receive_callback_;
    std::function<void()> on_connect_callback_;
    std::function<void()> on_disconnect_callback_;
    std::atomic<bool> connected_{false};

    void doConnect();
    void doRead();
    void scheduleReconnect();
};

#endif