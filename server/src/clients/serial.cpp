#include "clients/serial.hpp"
#include "log.hpp"
#include <algorithm>
#include <boost/asio/post.hpp>
#include <boost/asio/thread_pool.hpp>
#include <boost/bind/bind.hpp>
#include <boost/shared_array.hpp>
#include <chrono>
#include <mutex>
#include <numeric>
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

class SerialImpl : private boost::noncopyable {
  public:
    SerialImpl(boost::asio::io_context &io_context)
        : ioc(io_context), port(io_context), backgroundThread(), open(false),
          error(false) {}

    boost::asio::io_context &ioc;
    boost::asio::serial_port port;
    std::thread backgroundThread;
    bool open;
    bool error;
    mutable std::mutex errorMutex;

    /// Data are queued here before they go in writeBuffer
    std::vector<char> writeQueue;
    boost::shared_array<char> writeBuffer;
    size_t writeBufferSize;
    std::mutex writeQueueMutex;
    boost::asio::streambuf readBuffer;

    /// Read complete callback
    std::function<void(std::string &)> callback;
};

Serial::Serial(boost::asio::io_context &io_context, const std::string &devname,
               unsigned int baud_rate,
               boost::asio::serial_port_base::parity opt_parity,
               boost::asio::serial_port_base::character_size opt_csize,
               boost::asio::serial_port_base::flow_control opt_flow,
               boost::asio::serial_port_base::stop_bits opt_stop)
    : pimpl(new SerialImpl(io_context)) {
    setErrorStatus(true); // If an exception is thrown, error_ remains true
    pimpl->port.open(devname);
    pimpl->port.set_option(boost::asio::serial_port_base::baud_rate(baud_rate));
    pimpl->port.set_option(opt_parity);
    pimpl->port.set_option(opt_csize);
    pimpl->port.set_option(opt_flow);
    pimpl->port.set_option(opt_stop);

    // This gives some work to the io_service before it is started
    pimpl->ioc.post(boost::bind(&Serial::doRead, this));

    std::thread t(boost::bind(&boost::asio::io_service::run, &pimpl->ioc));
    pimpl->backgroundThread.swap(t);
    setErrorStatus(false); // If we get here, no error
    pimpl->open = true;    // Port is now open
}

bool Serial::isOpen() const { return pimpl->open; }

bool Serial::errorStatus() const {
    std::lock_guard<std::mutex> l(pimpl->errorMutex);
    return pimpl->error;
}

void Serial::close() {
    if (!isOpen())
        return;

    pimpl->open = false;
    pimpl->ioc.post(boost::bind(&Serial::doClose, this));
    pimpl->backgroundThread.join();
    pimpl->ioc.reset();
    if (errorStatus()) {
        throw(boost::system::system_error(boost::system::error_code(),
                                          "Error while closing the device"));
    }
}

void Serial::write(const char *data, size_t size) {
    {
        std::lock_guard<std::mutex> l(pimpl->writeQueueMutex);
        pimpl->writeQueue.insert(pimpl->writeQueue.end(), data, data + size);
    }
    pimpl->ioc.post(boost::bind(&Serial::doWrite, this));
}

void Serial::write(const std::vector<char> &data) {
    {
        std::lock_guard<std::mutex> l(pimpl->writeQueueMutex);
        pimpl->writeQueue.insert(pimpl->writeQueue.end(), data.begin(),
                                 data.end());
    }
    pimpl->ioc.post(boost::bind(&Serial::doWrite, this));
}

void Serial::writeString(const std::string &s) {
    {
        std::lock_guard<std::mutex> l(pimpl->writeQueueMutex);
        pimpl->writeQueue.insert(pimpl->writeQueue.end(), s.begin(), s.end());
    }
    pimpl->ioc.post(boost::bind(&Serial::doWrite, this));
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
    boost::asio::async_read_until(
        pimpl->port, pimpl->readBuffer, '\n',
        boost::bind(&Serial::readEnd, this, boost::asio::placeholders::error,
                    boost::asio::placeholders::bytes_transferred));
}

void Serial::readEnd(const boost::system::error_code &error,
                     __attribute__((unused)) size_t bytes_transferred) {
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
        if (pimpl->callback) {
            std::string line;
            std::istream is(&pimpl->readBuffer);
            std::getline(is, line);
            if (!line.empty() && line[line.size() - 1] == '\r')
                line.erase(line.size() - 1);
            pimpl->callback(line);
        }
        doRead();
    }
}

void Serial::doWrite() {
    // If a write operation is already in progress, do nothing
    if (pimpl->writeBuffer == 0) {
        std::lock_guard<std::mutex> l(pimpl->writeQueueMutex);
        pimpl->writeBufferSize = pimpl->writeQueue.size();
        pimpl->writeBuffer.reset(new char[pimpl->writeQueue.size()]);
        copy(pimpl->writeQueue.begin(), pimpl->writeQueue.end(),
             pimpl->writeBuffer.get());
        pimpl->writeQueue.clear();
        async_write(pimpl->port,
                    boost::asio::buffer(pimpl->writeBuffer.get(),
                                        pimpl->writeBufferSize),
                    boost::bind(&Serial::writeEnd, this,
                                boost::asio::placeholders::error));
    }
}

void Serial::writeEnd(const boost::system::error_code &error) {
    if (!error) {
        std::lock_guard<std::mutex> l(pimpl->writeQueueMutex);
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
        async_write(pimpl->port,
                    boost::asio::buffer(pimpl->writeBuffer.get(),
                                        pimpl->writeBufferSize),
                    boost::bind(&Serial::writeEnd, this,
                                boost::asio::placeholders::error));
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
    std::lock_guard<std::mutex> l(pimpl->errorMutex);
    pimpl->error = e;
}

void Serial::setCallback(const std::function<void(std::string &)> &callback) {
    pimpl->callback = callback;
}

void Serial::clearCallback() {
    std::function<void(std::string &)> empty;
    pimpl->callback.swap(empty);
}

std::shared_ptr<Serial>
Serial::fromMessage(boost::asio::io_context &io_context,
                    const std::string &messageContent, unsigned int baud_rate,
                    boost::asio::serial_port_base::parity opt_parity,
                    boost::asio::serial_port_base::character_size opt_csize,
                    boost::asio::serial_port_base::flow_control opt_flow,
                    boost::asio::serial_port_base::stop_bits opt_stop) {
    boost::asio::thread_pool thread_pool(4);
    std::mutex mutex;
    std::shared_ptr<Serial> foundSerial;
    bool success = false;
    std::vector<std::string> availablePorts = getAvailablePorts();
    if (availablePorts.empty()) {
        LOG(error) << "No serial ports available";
        return nullptr;
    }

    std::string availablePortsStr = std::accumulate(
        availablePorts.begin(), availablePorts.end(), std::string(),
        [](const std::string &a, const std::string &b) -> std::string {
            return a + b + " ";
        });
    LOG(info) << "Available serial ports: " + availablePortsStr;

    for (const auto &port : availablePorts) {
        boost::asio::post(thread_pool, [&]() {
            try {
                std::shared_ptr<Serial> serial = std::make_shared<Serial>(
                    io_context, port, baud_rate, opt_parity, opt_csize,
                    opt_flow, opt_stop);
                serial->setCallback([&serial, &success, &foundSerial,
                                     &messageContent, &mutex,
                                     &port](std::string &line) {
                    if (line.find(messageContent) != std::string::npos) {
                        std::lock_guard<std::mutex> lock(mutex);
                        LOG(info) << "Found serial port " << port
                                  << " with message: " << messageContent;
                        foundSerial = serial;
                        success = true;
                        serial->clearCallback();
                    }
                });
                std::this_thread::sleep_for(std::chrono::seconds(2));
            } catch (const std::exception &) {
                LOG(error) << "Failed to open port " << port;
            }
        });
    }

    thread_pool.join();

    if (!success) {
        LOG(error) << "Could not find serial port with message";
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