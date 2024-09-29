#include "serial/antenna.hpp"
#include <iostream>

Antenna::Antenna() {
    // Search for Antenna port
    Serial *antenna = Serial::fromMessage("GNGGA", 9600);
    std::thread readThread([antenna]() {
        while (true) {
            std::string data = antenna->readStringUntil("\n");
            if (!data.empty()) {
                std::cout << data << std::endl;
            }
        }
    });
    readThread.detach();
}