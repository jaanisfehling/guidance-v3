#include "clients/antenna.hpp"
#include "clients/imu_client.hpp"
#include "clients/odometer.hpp"
#include "server/listener.hpp"
#include "server/websocket_state.hpp"
#include "utils.hpp"
#include <boost/asio/signal_set.hpp>
#include <iostream>
#include <thread>

int main(int argc, char **argv) {
    std::string doc_root = getenv_default("DOC_ROOT", ".");

    // Check if mock run
    std::string mock_run_path = getenv_default("MOCK_RUN", "");

    // Capture the Odometer signals
    boost::shared_ptr<Odometer> const &odometer =
        boost::make_shared<Odometer>(64.0, 10000);
    if (mock_run_path.empty())
        odometer->run();
    else
        odometer->mock_run();

    // Create the shared states
    boost::shared_ptr<websocket_state> const &ws_state =
        boost::make_shared<websocket_state>(doc_root);
    boost::shared_ptr<NavigationState> const &nav_state =
        boost::make_shared<NavigationState>(ws_state, odometer);

    // Connect to the IMU
    std::string imu_host = getenv_default("IMU_HOST", "192.168.36.160");
    std::string imu_port = getenv_default("IMU_PORT", "8111");
    std::unique_ptr<IMUClient> const &imu_client =
        std::make_unique<IMUClient>(nav_state, ws_state);
    if (mock_run_path.empty()) {
        imu_client->run(imu_host, imu_port);
    } else {
        imu_client->mock_run(mock_run_path);
    }

    // Find the GNSS Antenna
    Antenna antenna;

    // Websocket Server
    auto const address = net::ip::make_address("0.0.0.0");
    auto const port = 9000;
    auto const threads = 1;

    // The io_context is required for all I/O
    net::io_context ioc;

    // Create and launch a listening port
    boost::make_shared<listener>(ioc, tcp::endpoint{address, port}, ws_state,
                                 nav_state)
        ->run();

    // Capture SIGINT and SIGTERM to perform a clean shutdown
    net::signal_set signals(ioc, SIGINT, SIGTERM);
    signals.async_wait([&ioc](boost::system::error_code const &, int) {
        // Stop the io_context. This will cause run()
        // to return immediately, eventually destroying the
        // io_context and any remaining handlers in it.
        ioc.stop();
    });

    // Run the I/O service on the requested number of threads
    std::vector<std::thread> v;
    v.reserve(threads - 1);
    for (auto i = threads - 1; i > 0; --i)
        v.emplace_back([&ioc] { ioc.run(); });
    ioc.run();

    // (If we get here, it means we got a SIGINT or SIGTERM)

    // Block until all the threads exit
    for (auto &t : v)
        t.join();

    return EXIT_SUCCESS;
}
