#include "clients/antenna.hpp"
#include <iostream>

Antenna::Antenna() {
    // Search for Antenna port
    Serial *antenna = Serial::fromMessage("GNGGA", 9600);
    antenna->setTimeout(boost::posix_time::seconds(10));
    std::thread readThread([antenna]() {
        while (true) {
            std::string data = antenna->readStringUntil("\n");
            if (!data.empty()) {
            }
        }
    });
    readThread.detach();
}