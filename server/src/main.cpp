#include "clients/imu.hpp"
#include "clients/odometer.hpp"
#include "clients/tbc_logger.hpp"
#include "log.hpp"
#include "server/listener.hpp"
#include "server/websocket_state.hpp"
#include "utils.hpp"
#include <boost/asio/signal_set.hpp>
#include <thread>

int main() {
    std::string doc_root = getenv_default("DOC_ROOT", ".");
    std::string mock_run_path = getenv_default("MOCK_RUN", "");
    double odometer_diameter =
        std::stod(getenv_default("ODOMETER_DIAMETER_IN_MM", "63.66"));
    int odometer_pulses_per_revolution =
        std::stoi(getenv_default("ODOMETER_PULSES_PER_REVOLUTION", "10000"));

    // Database
    std::shared_ptr<Database> database = std::make_shared<Database>();

    // Capture the Odometer signals
    int last_steps = database->read_last().odometer_steps;
    std::shared_ptr<Odometer> odometer = std::make_shared<Odometer>(
        odometer_diameter, odometer_pulses_per_revolution, last_steps);
    if (mock_run_path.empty())
        odometer->run();
    else
        odometer->mock_run();

    boost::asio::io_context serial_ioc;
    std::shared_ptr<Serial> antenna;
    antenna = std::make_shared<Serial>(
        serial_ioc, getenv_default("ANTENNA_PORT", "/dev/ttyACM0"), 9600);

    // Create the shared states
    boost::shared_ptr<websocket_state> ws_state =
        boost::make_shared<websocket_state>(doc_root);
    boost::shared_ptr<NavigationState> nav_state =
        boost::make_shared<NavigationState>(ws_state, database, odometer);

    // Connect to the IMU
    std::shared_ptr<IMU> imu =
        std::make_shared<IMU>(nav_state, odometer, antenna);
    if (mock_run_path.empty())
        imu->run();
    else
        imu->mock_run(mock_run_path);

    std::string broker_address =
        getenv_default("MQTT_BROKER_ADDRESS", "localhost");
    int broker_port = std::stoi(getenv_default("MQTT_BROKER_PORT", "1883"));
    std::shared_ptr<TBCLogger> tbc_logger = std::make_shared<TBCLogger>(
        broker_address, broker_port, "nabc/tum_boring", nav_state);
    tbc_logger->run();

    // Websocket Server
    auto const address = boost::asio::ip::make_address("0.0.0.0");
    auto const port = 9000;
    auto const threads = 1;

    // Create and launch a listening port
    boost::asio::io_context server_ioc;
    boost::make_shared<listener>(server_ioc, tcp::endpoint{address, port},
                                 ws_state, nav_state)
        ->run();

    // Capture SIGINT and SIGTERM to perform a clean shutdown
    boost::asio::signal_set signals(server_ioc, SIGINT, SIGTERM);
    signals.async_wait([&server_ioc](boost::system::error_code const &, int) {
        // Stop the io_context. This will cause run()
        // to return immediately, eventually destroying the
        // io_context and any remaining handlers in it.
        server_ioc.stop();
    });

    // Run the I/O service on the requested number of threads
    std::vector<std::thread> v;
    v.reserve(threads - 1);
    for (auto i = threads - 1; i > 0; --i)
        v.emplace_back([&server_ioc] { server_ioc.run(); });
    server_ioc.run();

    // (If we get here, it means we got a SIGINT or SIGTERM)

    // Block until all the threads exit
    for (auto &t : v)
        t.join();

    return EXIT_SUCCESS;
}
