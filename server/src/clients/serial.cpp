#include "clients/serial.hpp"
#include <algorithm>
#include <boost/bind/bind.hpp>
#include <boost/thread.hpp>
#include <chrono>
#include <iostream>
#include <string>
#include <vector>
#ifdef __linux__
#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#elif __APPLE__
#include <IOKit/IOKitLib.h>
#include <IOKit/serial/IOSerialKeys.h>
#endif

using namespace std;
using namespace boost;

Serial::Serial()
    : io(), port(io), timer(io), timeout(boost::posix_time::seconds(0)) {}

Serial::Serial(const std::string &devname, unsigned int baud_rate,
               asio::serial_port_base::parity opt_parity,
               asio::serial_port_base::character_size opt_csize,
               asio::serial_port_base::flow_control opt_flow,
               asio::serial_port_base::stop_bits opt_stop)
    : io(), port(io), timer(io), timeout(boost::posix_time::seconds(0)) {
    open(devname, baud_rate, opt_parity, opt_csize, opt_flow, opt_stop);
}

void Serial::open(const std::string &devname, unsigned int baud_rate,
                  asio::serial_port_base::parity opt_parity,
                  asio::serial_port_base::character_size opt_csize,
                  asio::serial_port_base::flow_control opt_flow,
                  asio::serial_port_base::stop_bits opt_stop) {
    this->devname = devname;
    if (isOpen())
        close();
    port.open(devname);
    port.set_option(asio::serial_port_base::baud_rate(baud_rate));
    port.set_option(opt_parity);
    port.set_option(opt_csize);
    port.set_option(opt_flow);
    port.set_option(opt_stop);
}

bool Serial::isOpen() const { return port.is_open(); }

void Serial::close() {
    if (isOpen() == false)
        return;
    port.close();
}

void Serial::setTimeout(const boost::posix_time::time_duration &t) {
    timeout = t;
}

void Serial::write(const char *data, size_t size) {
    asio::write(port, asio::buffer(data, size));
}

void Serial::write(const std::vector<char> &data) {
    asio::write(port, asio::buffer(&data[0], data.size()));
}

void Serial::writeString(const std::string &s) {
    asio::write(port, asio::buffer(s.c_str(), s.size()));
}

void Serial::read(char *data, size_t size) {
    if (readData.size() > 0) // If there is some data from a previous read
    {
        istream is(&readData);
        size_t toRead = min(readData.size(), size); // How many bytes to read?
        is.read(data, toRead);
        data += toRead;
        size -= toRead;
        if (size == 0)
            return; // If read data was enough, just return
    }

    setupParameters = ReadSetupParameters(data, size);
    performReadSetup(setupParameters);

    // For this code to work, there should always be a timeout, so the
    // request for no timeout is translated into a very long timeout
    if (timeout != boost::posix_time::seconds(0))
        timer.expires_from_now(timeout);
    else
        timer.expires_from_now(boost::posix_time::hours(100000));

    timer.async_wait(
        boost::bind(&Serial::timeoutExpired, this, asio::placeholders::error));

    result = resultInProgress;
    bytesTransferred = 0;
    for (;;) {
        io.run_one();
        switch (result) {
        case resultSuccess:
            timer.cancel();
            return;
        case resultTimeoutExpired:
            port.cancel();
            throw(timeout_exception("Timeout expired"));
        case resultError:
            timer.cancel();
            port.cancel();
            throw(boost::system::system_error(boost::system::error_code(),
                                              "Error while reading"));
            // if resultInProgress remain in the loop
        }
    }
}

std::vector<char> Serial::read(size_t size) {
    vector<char> result(size, '\0'); // Allocate a vector with the desired size
    read(&result[0], size);          // Fill it with values
    return result;
}

std::string Serial::readString(size_t size) {
    string result(size, '\0'); // Allocate a string with the desired size
    read(&result[0], size);    // Fill it with values
    return result;
}

std::string Serial::readStringUntil(const std::string &delim) {
    // Note: if readData contains some previously read data, the call to
    // async_read_until (which is done in performReadSetup) correctly handles
    // it. If the data is enough it will also immediately call readCompleted()
    setupParameters = ReadSetupParameters(delim);
    performReadSetup(setupParameters);

    // For this code to work, there should always be a timeout, so the
    // request for no timeout is translated into a very long timeout
    if (timeout != boost::posix_time::seconds(0))
        timer.expires_from_now(timeout);
    else
        timer.expires_from_now(boost::posix_time::hours(100000));

    timer.async_wait(
        boost::bind(&Serial::timeoutExpired, this, asio::placeholders::error));

    result = resultInProgress;
    bytesTransferred = 0;
    for (;;) {
        io.run_one();
        switch (result) {
        case resultSuccess: {
            timer.cancel();
            bytesTransferred -= delim.size(); // Don't count delim
            istream is(&readData);
            string result(bytesTransferred, '\0'); // Alloc string
            is.read(&result[0], bytesTransferred); // Fill values
            is.ignore(delim.size()); // Remove delimiter from stream
            return result;
        }
        case resultTimeoutExpired:
            port.cancel();
            throw(timeout_exception("Timeout expired"));
        case resultError:
            timer.cancel();
            port.cancel();
            throw(boost::system::system_error(boost::system::error_code(),
                                              "Error while reading"));
            // if resultInProgress remain in the loop
        }
    }
}

Serial::~Serial() {}

void Serial::performReadSetup(const ReadSetupParameters &param) {
    if (param.fixedSize) {
        asio::async_read(port, asio::buffer(param.data, param.size),
                         boost::bind(&Serial::readCompleted, this,
                                     asio::placeholders::error,
                                     asio::placeholders::bytes_transferred));
    } else {
        asio::async_read_until(
            port, readData, param.delim,
            boost::bind(&Serial::readCompleted, this, asio::placeholders::error,
                        asio::placeholders::bytes_transferred));
    }
}

void Serial::timeoutExpired(const boost::system::error_code &error) {
    if (!error && result == resultInProgress)
        result = resultTimeoutExpired;
}

void Serial::readCompleted(const boost::system::error_code &error,
                           const size_t bytesTransferred) {
    if (!error) {
        result = resultSuccess;
        this->bytesTransferred = bytesTransferred;
        return;
    }

    // In case a asynchronous operation is cancelled due to a timeout,
    // each OS seems to have its way to react.
#if defined(__APPLE__)
    if (error.value() == 45) {
        // Bug on OS X, it might be necessary to repeat the setup
        // http://osdir.com/ml/lib.boost.asio.user/2008-08/msg00004.html
        performReadSetup(setupParameters);
        return;
    }
#else // Linux
    if (error.value() == 125)
        return; // Linux outputs error 125
#endif

    result = resultError;
}

Serial *Serial::fromMessage(const std::string &messageContent,
                            unsigned int baud_rate,
                            asio::serial_port_base::parity opt_parity,
                            asio::serial_port_base::character_size opt_csize,
                            asio::serial_port_base::flow_control opt_flow,
                            asio::serial_port_base::stop_bits opt_stop) {
    std::vector<boost::thread> threads;
    boost::mutex mutex;
    Serial *foundSerial;
    bool success = false;
    std::vector<std::string> availablePorts = getAvailablePorts();
    if (availablePorts.empty()) {
        std::cerr << "No serial ports available" << std::endl;
        return nullptr;
    }
    std::cout << "Available serial ports: ";
    for (std::string port : availablePorts) {
        std::cout << port << ", ";
    }
    std::cout << std::endl;

    for (const auto &port : availablePorts) {
        threads.emplace_back([&, port]() {
            try {
                Serial *serial = new Serial(port, baud_rate, opt_parity,
                                            opt_csize, opt_flow, opt_stop);
                serial->setTimeout(boost::posix_time::seconds(2));

                for (int i = 0; i < 50; ++i) { // Try to read up to 10 messages
                    try {
                        std::string message = serial->readStringUntil("\r\n");
                        if (message.find(messageContent) != std::string::npos) {
                            boost::lock_guard<boost::mutex> lock(mutex);
                            std::cout << "Found serial port " << port
                                      << " with message: " << messageContent
                                      << std::endl;
                            foundSerial = serial;
                            success = true;
                            return;
                        }
                    } catch (const timeout_exception &) {
                        std::cerr << "Timeout reading port " << port
                                  << std::endl;
                    }
                }
                serial->close();
                delete serial;
            } catch (const std::exception &) {
                std::cerr << "Failed to open port " << port << std::endl;
            }
        });
    }

    for (auto &thread : threads) {
        thread.join();
    }

    if (!success) {
        std::cerr << "Could not find serial port with message" << std::endl;
        return nullptr;
    }
    return foundSerial;
}

std::vector<std::string> Serial::getAvailablePorts() {
    std::vector<std::string> ports;

#ifdef __linux__
    DIR *dir = opendir("/dev");
    if (dir) {
        struct dirent *entry;
        while ((entry = readdir(dir)) != nullptr) {
            std::string name = entry->d_name;
            if (name.substr(0, 3) == "tty" && name != "tty") {
                std::string fullPath = "/dev/" + name;
                struct stat st;
                if (stat(fullPath.c_str(), &st) == 0 && S_ISCHR(st.st_mode)) {
                    ports.push_back(fullPath);
                }
            }
        }
        closedir(dir);
    }
#elif __APPLE__
    io_iterator_t serialPortIterator;
    kern_return_t kernResult = IOServiceGetMatchingServices(
        kIOMainPortDefault, IOServiceMatching(kIOSerialBSDServiceValue),
        &serialPortIterator);

    if (KERN_SUCCESS == kernResult) {
        io_object_t serialService;
        while ((serialService = IOIteratorNext(serialPortIterator))) {
            CFTypeRef bsdPathAsCFString = IORegistryEntryCreateCFProperty(
                serialService, CFSTR(kIOCalloutDeviceKey), kCFAllocatorDefault,
                0);
            if (bsdPathAsCFString) {
                char path[1024];
                Boolean result =
                    CFStringGetCString((CFStringRef)bsdPathAsCFString, path,
                                       1024, kCFStringEncodingASCII);
                if (result) {
                    ports.push_back(path);
                }
                CFRelease(bsdPathAsCFString);
            }
            IOObjectRelease(serialService);
        }
        IOObjectRelease(serialPortIterator);
    }
#endif
    return ports;
}