#ifndef I2CDEVICES_HPP
#define I2CDEVICES_HPP

#include <string>
#include <cstdint>
#include <vector>

class I2cDevice {
    public:
        I2cDevice(const std::string& device_path, uint8_t address);
        ~I2cDevice();

        I2cDevice(const I2cDevice&) = delete;
        I2cDevice& operator=(const I2cDevice&) = delete;
        
        bool writeByte(uint8_t value) const;
        bool writeBytes(const std::vector<uint8_t>& data) const;
    private:
        int m_fd = -1;
};

#endif //I2CDEVICES_HPP