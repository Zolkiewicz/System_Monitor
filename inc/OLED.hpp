#ifndef OLED_HPP
#define OLED_HPP
#include <cstddef>
#include <cstdint>
#include <array>
#include <string>
#include "I2cDevice.hpp"

class OLED {
    public:
        explicit OLED(I2cDevice& device);
        ~OLED() = default;
        bool init();
        bool sendCommand(uint8_t cmd);
        void set_pixel(uint8_t x, uint8_t y, bool state); // state = on / off
        void clear();
        void update();
        void drawChar(int x, int y, char c, bool state = true);
        void drawText(int x, int y, const std::string& text, bool state = true);
    private:
        static constexpr std::size_t width = 128;
        static constexpr std::size_t height = 64;
        static constexpr std::size_t buffer_size = (width * height) / 8; // 1024 bajty
        I2cDevice& m_device;
        std::array<uint8_t, buffer_size> m_buffer{};
};




#endif //OLED_HPPa