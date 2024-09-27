#include "serial_device.hpp"
#include <chrono>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <iostream>
#include <thread>

#if defined(__linux__)
#include <libudev.h>
#endif

SerialDevice::SerialDevice(std::string message_to_find) {
    search_found = false;
    found_port = find_serial_port_with_message(message_to_find);
}

void SerialDevice::async_read_handler(const boost::system::error_code &ec,
                                      std::size_t bytes_transferred,
                                      const std::string &port_name,
                                      char *buffer, std::string &collected_data,
                                      const std::string &search_str,
                                      boost::asio::serial_port &serial) {
    if (!ec && bytes_transferred > 0) {
        collected_data.append(buffer, bytes_transferred);

        // Check if the search string is found
        if (collected_data.find(search_str) != std::string::npos) {
            if (!search_found) {
                search_found = true;
                found_port = port_name;
                std::cout << "Search string found on port: " << port_name
                          << std::endl;
            }
        } else {
            // Continue reading asynchronously if search string not found
            if (!search_found) {
                serial.async_read_some(boost::asio::buffer(buffer, 1024),
                                       [&](const boost::system::error_code &ec,
                                           std::size_t bytes_transferred) {
                                           async_read_handler(
                                               ec, bytes_transferred, port_name,
                                               buffer, collected_data,
                                               search_str, serial);
                                       });
            }
        }
    } else {
        std::cerr << "Error on port " << port_name << ": " << ec.message()
                  << std::endl;
    }
}

// Function to enumerate serial ports on the system
std::vector<std::string> SerialDevice::enumerate_serial_ports() {
    std::vector<std::string> ports;

#if defined(__linux__)
    // For Linux: Use udev to list serial ports
    struct udev *udev = udev_new();
    struct udev_enumerate *enumerate = udev_enumerate_new(udev);
    udev_enumerate_add_match_subsystem(enumerate, "tty");
    udev_enumerate_scan_devices(enumerate);

    struct udev_list_entry *devices = udev_enumerate_get_list_entry(enumerate);
    struct udev_list_entry *dev_list_entry;
    udev_list_entry_foreach(dev_list_entry, devices) {
        const char *path = udev_list_entry_get_name(dev_list_entry);
        struct udev_device *dev = udev_device_new_from_syspath(udev, path);
        const char *dev_node = udev_device_get_devnode(dev);

        if (dev_node) {
            ports.push_back(dev_node);
        }

        udev_device_unref(dev);
    }

    udev_enumerate_unref(enumerate);
    udev_unref(udev);

#elif defined(__APPLE__)
    // For macOS: Scan for devices in /dev/
    DIR *dir = opendir("/dev");
    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_CHR &&
            std::strncmp(entry->d_name, "cu.", 3) == 0) {
            ports.push_back("/dev/" + std::string(entry->d_name));
        }
    }
    closedir(dir);
#endif

    return ports;
}

void SerialDevice::start_async_read(boost::asio::io_service &io_service,
                                    const std::string &port_name,
                                    const std::string &search_str) {
    try {
        auto serial =
            std::make_shared<boost::asio::serial_port>(io_service, port_name);
        serial->set_option(boost::asio::serial_port_base::baud_rate(9600));
        serial->set_option(boost::asio::serial_port_base::character_size(8));
        serial->set_option(boost::asio::serial_port_base::parity(
            boost::asio::serial_port_base::parity::none));
        serial->set_option(boost::asio::serial_port_base::stop_bits(
            boost::asio::serial_port_base::stop_bits::one));
        serial->set_option(boost::asio::serial_port_base::flow_control(
            boost::asio::serial_port_base::flow_control::none));

        // Buffer and data collection for this serial port
        char *buffer = new char[1024];
        std::string collected_data;

        // Start asynchronous reading
        serial->async_read_some(
            boost::asio::buffer(buffer, 1024),
            [buffer, &collected_data, port_name, search_str, serial,
             this](const boost::system::error_code &ec,
                   std::size_t bytes_transferred) {
                async_read_handler(ec, bytes_transferred, port_name, buffer,
                                   collected_data, search_str, *serial);
            });

    } catch (boost::system::system_error &e) {
        std::cerr << "Error opening port " << port_name << ": " << e.what()
                  << std::endl;
    }
}

std::string
SerialDevice::find_serial_port_with_message(const std::string &search_str) {
    boost::asio::io_service io_service;
    std::vector<std::string> ports = enumerate_serial_ports();

    // Start async read on each port
    for (const auto &port : ports) {
        start_async_read(io_service, port, search_str);
    }

    io_service.run();
    if (!search_found) {
        std::cerr << "Search string not found on any serial port" << std::endl;
    }
    return found_port;
}
