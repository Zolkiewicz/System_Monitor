#include "I2cDevice.hpp"
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <stdexcept>
#include <linux/i2c-dev.h>


I2cDevice::I2cDevice(const std::string& device_path, uint8_t address) {
    m_fd = open(device_path.c_str(), O_RDWR);

    if (m_fd == -1) 
        throw std::runtime_error("Device could not be opened:" + device_path);

    if (ioctl(m_fd, I2C_SLAVE, address) != 0) {
        close(m_fd);
        m_fd = -1;
        throw std::runtime_error("Address could not reached:" + std::to_string(address));
    }

}

I2cDevice::~I2cDevice() {
    if (m_fd > -1) {
        close(m_fd);
        m_fd = -1;
    }
}

bool I2cDevice::writeByte(uint8_t value) const {
    return write(m_fd, &value, 1) == 1;
}

bool I2cDevice::writeBytes(const std::vector<uint8_t>& data) const {
    if (data.empty()) {
        return true;
    }
    return write(m_fd, data.data(), data.size()) == static_cast<ssize_t>(data.size());
}