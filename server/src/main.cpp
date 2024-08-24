#include "listener.hpp"
#include "shared_state.hpp"
#include "imu_client.hpp"
#include "utils.hpp"
#include "odometer.hpp"
#include <boost/asio/signal_set.hpp>
#include <iostream>
#include <thread>

// Include this only once globally
#include <boost/json/src.hpp>

int main(int argc, char** argv)
{
    if(argc < 2)
    {
        std::cerr << "Required positional args: <IMU host> <IMU port>\n";
        return 1;
    }
    char* imu_host = argv[1];
    char* imu_port = argv[2];

    // Websocket Server
    auto const address = net::ip::make_address("0.0.0.0");
    auto const port = 9000;
    auto const threads = 1;

    // The io_context is required for all I/O
    net::io_context ioc;

    std::string doc_root = getenv_default("DOC_ROOT", ".");

    // Create the shared websocket state
    boost::shared_ptr<shared_state> const& ws_state = boost::make_shared<shared_state>(doc_root);

    // Check if mock run
    std::string mock_run_path = getenv_default("MOCK_RUN", "");
    std::cout << "Mock run using file " + mock_run_path << std::endl;

    // Capture the Odometer signals
    boost::shared_ptr<Odometer> const& odometer = boost::make_shared<Odometer>(64.0, 10000);
    if (!mock_run_path.empty()) odometer->mock_run();
    else odometer->run();

    // Connect to the IMU
    boost::shared_ptr<IMUClient> const& imu_client = boost::make_shared<IMUClient>(ws_state, odometer);
    if (!mock_run_path.empty()) imu_client->mock_run(mock_run_path);
    else imu_client->run(imu_host, imu_port);

    // Create and launch a listening port
    boost::make_shared<listener>(
        ioc,
        tcp::endpoint{address, port},
        ws_state)->run();

    // Capture SIGINT and SIGTERM to perform a clean shutdown
    net::signal_set signals(ioc, SIGINT, SIGTERM);
    signals.async_wait(
        [&ioc](boost::system::error_code const&, int)
        {
            // Stop the io_context. This will cause run()
            // to return immediately, eventually destroying the
            // io_context and any remaining handlers in it.
            ioc.stop();
        });

    // Run the I/O service on the requested number of threads
    std::vector<std::thread> v;
    v.reserve(threads - 1);
    for(auto i = threads - 1; i > 0; --i)
        v.emplace_back(
        [&ioc]
        {
            ioc.run();
        });
    ioc.run();

    // (If we get here, it means we got a SIGINT or SIGTERM)

    // Block until all the threads exit
    for(auto& t : v)
        t.join();
    
    return EXIT_SUCCESS;
}
