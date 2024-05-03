#include "net.hpp"
#include "listener.hpp"
#include "shared_state.hpp"

#include <array>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include <boost/asio.hpp>
#include <boost/json.hpp>
#include <boost/json/src.hpp>
#include <boost/asio/signal_set.hpp>
#include <boost/smart_ptr.hpp>
#include <ixblue_stdbin_decoder/stdbin_decoder.h>

using boost::asio::ip::tcp;
using namespace boost::json;


int main(int argc, char** argv)
{
    // Websocket Server

    auto const address = net::ip::make_address("0.0.0.0");
    auto const port = 9000;
    auto const threads = 1;

    // The io_context is required for all I/O
    net::io_context ioc;

    // Create and launch a listening port
    boost::make_shared<listener>(
        ioc,
        tcp::endpoint{address, port},
        boost::make_shared<shared_state>())->run();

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
    
    // IMU TCP Client

    // boost::asio::io_service io;
    // tcp::resolver resolver(io);
    // tcp::resolver::query query(tcp::v4(), "192.168.36.160", "8111");
    // tcp::resolver::iterator iterator = resolver.resolve(query);
    // std::cout << "Connecting to TCP server " << argv[1] << " on port " << argv[2] << '\n';
    // tcp::socket socket{io};
    // try
    // {
    //     boost::asio::connect(socket, iterator);
    // }
    // catch(const boost::system::system_error& e)
    // {
    //     std::cerr << "Failed to connect to the socket: " << e.what();
    //     return 1;
    // }

    // std::array<uint8_t, 9000> recvBuffer;
    // ixblue_stdbin_decoder::StdBinDecoder decoder;
    // auto lastPrint = std::chrono::steady_clock::now();
    // try
    // {
    //     while(true)
    //     {
    //         const auto bytesRead = socket.read_some(boost::asio::buffer(recvBuffer));

    //         decoder.addNewData(recvBuffer.data(), bytesRead);
    //         while(decoder.parseNextFrame())
    //         {
    //             if((std::chrono::steady_clock::now() - lastPrint) >
    //                std::chrono::seconds{1})
    //             {
    //                 const auto nav = decoder.getLastNavData();
    //                 if(nav.position.is_initialized())
    //                 {
    //                     double lat = nav.position->latitude_deg;
    //                     double lon = nav.position->longitude_deg;
    //                     double alt = nav.position->altitude_m;

    //                     // Create a JSON object
    //                     boost::json::object json;
    //                     json["latitude"] = lat;
    //                     json["longitude"] = lon;
    //                     json["altitude"] = alt;

    //                     // Convert the JSON object to a string
    //                     std::string jsonStr = boost::json::serialize(json);

    //                     // Send the JSON string to the WebSocket client


    //                     lastPrint = std::chrono::steady_clock::now();
    //                 }
    //                 else
    //                 {
    //                     std::cout << "Last nav frame received does not contain position\n";
    //                 }
    //             }
    //         }
    //     }
    // }
    // catch (const std::runtime_error& e)
    // {
    //     std::cerr << "Parser error: " << e.what() << '\n';
    //     return 1;
    // }
}
