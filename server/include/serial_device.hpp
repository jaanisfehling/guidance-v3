#ifndef SERIAL_DEVICE_HPP
#define SERIAL_DEVICE_HPP

#include <atomic>
#include <string>

class SerialDevice {
  public:
    SerialDevice(std::string message_to_find);

  private:
    std::atomic<bool> search_found(false);
    std::string found_port;
};

#endif