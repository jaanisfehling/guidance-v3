#include "clients/serial.hpp"
#include <algorithm>
#include <boost/bind/bind.hpp>
#include <boost/shared_array.hpp>
#include <chrono>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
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

class SerialImpl : private boost::noncopyable {
  public:
    SerialImpl()
        : io(), port(io), backgroundThread(), open(false), error(false) {}

    boost::asio::io_service io;    ///< Io service object
    boost::asio::serial_port port; ///< Serial port object
    std::thread backgroundThread;  ///< Thread that runs read/write operations
    bool open;                     ///< True if port open
    bool error;                    ///< Error flag
    mutable std::mutex errorMutex; ///< Mutex for access to error

    /// Data are queued here before they go in writeBuffer
    std::vector<char> writeQueue;
    boost::shared_array<char> writeBuffer;   ///< Data being written
    size_t writeBufferSize;                  ///< Size of writeBuffer
    std::mutex writeQueueMutex;              ///< Mutex for access to writeQueue
    char readBuffer[Serial::readBufferSize]; ///< data being read

    /// Read complete callback
    std::function<void(const char *, size_t)> callback;
};

Serial::Serial() : pimpl(new SerialImpl) {}

Serial::Serial(const std::string &devname, unsigned int baud_rate,
               asio::serial_port_base::parity opt_parity,
               asio::serial_port_base::character_size opt_csize,
               asio::serial_port_base::flow_control opt_flow,
               asio::serial_port_base::stop_bits opt_stop)
    : pimpl(new SerialImpl) {
    open(devname, baud_rate, opt_parity, opt_csize, opt_flow, opt_stop);
}

void Serial::open(const std::string &devname, unsigned int baud_rate,
                  asio::serial_port_base::parity opt_parity,
                  asio::serial_port_base::character_size opt_csize,
                  asio::serial_port_base::flow_control opt_flow,
                  asio::serial_port_base::stop_bits opt_stop) {
    if (isOpen())
        close();

    setErrorStatus(true); // If an exception is thrown, error_ remains true
    pimpl->port.open(devname);
    pimpl->port.set_option(asio::serial_port_base::baud_rate(baud_rate));
    pimpl->port.set_option(opt_parity);
    pimpl->port.set_option(opt_csize);
    pimpl->port.set_option(opt_flow);
    pimpl->port.set_option(opt_stop);

    // This gives some work to the io_service before it is started
    pimpl->io.post(boost::bind(&Serial::doRead, this));

    thread t(boost::bind(&asio::io_service::run, &pimpl->io));
    pimpl->backgroundThread.swap(t);
    setErrorStatus(false); // If we get here, no error
    pimpl->open = true;    // Port is now open
}

bool Serial::isOpen() const { return pimpl->open; }

bool Serial::errorStatus() const {
    lock_guard<mutex> l(pimpl->errorMutex);
    return pimpl->error;
}

void Serial::close() {
    if (!isOpen())
        return;

    pimpl->open = false;
    pimpl->io.post(boost::bind(&Serial::doClose, this));
    pimpl->backgroundThread.join();
    pimpl->io.reset();
    if (errorStatus()) {
        throw(boost::system::system_error(boost::system::error_code(),
                                          "Error while closing the device"));
    }
}

void Serial::write(const char *data, size_t size) {
    {
        lock_guard<mutex> l(pimpl->writeQueueMutex);
        pimpl->writeQueue.insert(pimpl->writeQueue.end(), data, data + size);
    }
    pimpl->io.post(boost::bind(&Serial::doWrite, this));
}

void Serial::write(const std::vector<char> &data) {
    {
        lock_guard<mutex> l(pimpl->writeQueueMutex);
        pimpl->writeQueue.insert(pimpl->writeQueue.end(), data.begin(),
                                 data.end());
    }
    pimpl->io.post(boost::bind(&Serial::doWrite, this));
}

void Serial::writeString(const std::string &s) {
    {
        lock_guard<mutex> l(pimpl->writeQueueMutex);
        pimpl->writeQueue.insert(pimpl->writeQueue.end(), s.begin(), s.end());
    }
    pimpl->io.post(boost::bind(&Serial::doWrite, this));
}

Serial::~Serial() {
    if (isOpen()) {
        try {
            close();
        } catch (...) {
            // Don't throw from a destructor
        }
    }
}

void Serial::doRead() {
    pimpl->port.async_read_some(
        asio::buffer(pimpl->readBuffer, readBufferSize),
        boost::bind(&Serial::readEnd, this, asio::placeholders::error,
                    asio::placeholders::bytes_transferred));
}

void Serial::readEnd(const boost::system::error_code &error,
                     size_t bytes_transferred) {
    if (error) {
#ifdef __APPLE__
        if (error.value() == 45) {
            // Bug on OS X, it might be necessary to repeat the setup
            // http://osdir.com/ml/lib.boost.asio.user/2008-08/msg00004.html
            doRead();
            return;
        }
#endif //__APPLE__
       // error can be true even because the serial port was closed.
       // In this case it is not a real error, so ignore
        if (isOpen()) {
            doClose();
            setErrorStatus(true);
        }
    } else {
        if (pimpl->callback)
            pimpl->callback(pimpl->readBuffer, bytes_transferred);
        doRead();
    }
}

void Serial::doWrite() {
    // If a write operation is already in progress, do nothing
    if (pimpl->writeBuffer == 0) {
        lock_guard<mutex> l(pimpl->writeQueueMutex);
        pimpl->writeBufferSize = pimpl->writeQueue.size();
        pimpl->writeBuffer.reset(new char[pimpl->writeQueue.size()]);
        copy(pimpl->writeQueue.begin(), pimpl->writeQueue.end(),
             pimpl->writeBuffer.get());
        pimpl->writeQueue.clear();
        async_write(
            pimpl->port,
            asio::buffer(pimpl->writeBuffer.get(), pimpl->writeBufferSize),
            boost::bind(&Serial::writeEnd, this, asio::placeholders::error));
    }
}

void Serial::writeEnd(const boost::system::error_code &error) {
    if (!error) {
        lock_guard<mutex> l(pimpl->writeQueueMutex);
        if (pimpl->writeQueue.empty()) {
            pimpl->writeBuffer.reset();
            pimpl->writeBufferSize = 0;

            return;
        }
        pimpl->writeBufferSize = pimpl->writeQueue.size();
        pimpl->writeBuffer.reset(new char[pimpl->writeQueue.size()]);
        copy(pimpl->writeQueue.begin(), pimpl->writeQueue.end(),
             pimpl->writeBuffer.get());
        pimpl->writeQueue.clear();
        async_write(
            pimpl->port,
            asio::buffer(pimpl->writeBuffer.get(), pimpl->writeBufferSize),
            boost::bind(&Serial::writeEnd, this, asio::placeholders::error));
    } else {
        setErrorStatus(true);
        doClose();
    }
}

void Serial::doClose() {
    boost::system::error_code ec;
    pimpl->port.cancel(ec);
    if (ec)
        setErrorStatus(true);
    pimpl->port.close(ec);
    if (ec)
        setErrorStatus(true);
}

void Serial::setErrorStatus(bool e) {
    lock_guard<mutex> l(pimpl->errorMutex);
    pimpl->error = e;
}

void Serial::setReadCallback(
    const std::function<void(const char *, size_t)> &callback) {
    pimpl->callback = callback;
}

void Serial::clearReadCallback() {
    std::function<void(const char *, size_t)> empty;
    pimpl->callback.swap(empty);
}

Serial::Serial() : Serial() {}

Serial::Serial(const std::string &devname, unsigned int baud_rate,
               asio::serial_port_base::parity opt_parity,
               asio::serial_port_base::character_size opt_csize,
               asio::serial_port_base::flow_control opt_flow,
               asio::serial_port_base::stop_bits opt_stop)
    : Serial(devname, baud_rate, opt_parity, opt_csize, opt_flow, opt_stop) {}

void Serial::setCallback(
    const std::function<void(const char *, size_t)> &callback) {
    setReadCallback(callback);
}

void Serial::clearCallback() { clearReadCallback(); }

Serial *Serial::fromMessage(const std::string &messageContent,
                            unsigned int baud_rate,
                            asio::serial_port_base::parity opt_parity,
                            asio::serial_port_base::character_size opt_csize,
                            asio::serial_port_base::flow_control opt_flow,
                            asio::serial_port_base::stop_bits opt_stop) {
    std::vector<thread> threads;
    std::mutex mutex;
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
                serial->setCallback([&serial, &success, &foundSerial,
                                     &messageContent, &mutex,
                                     &port](const char *data, size_t size) {
                    std::string msg(data, size);
                    if (msg.find(messageContent) != std::string::npos) {
                        lock_guard<std::mutex> lock(mutex);
                        std::cout << "Found serial port " << port
                                  << " with message: " << messageContent
                                  << std::endl;
                        foundSerial = serial;
                        success = true;
                        return;
                    }
                });
                std::this_thread::sleep_for(std::chrono::seconds(5));
                serial->clearCallback();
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