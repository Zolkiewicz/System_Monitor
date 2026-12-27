#include "I2cDevice.hpp"
#include "OLED.hpp"
#include "system_info.hpp"
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>

static std::string formatValue(double value, const std::string& unit)
{
    if (std::isnan(value)) {
        return "N/A";
    }
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1) << value << unit;
    return oss.str();
}

int main()
{
    try {
        I2cDevice i2c("/dev/i2c-1", 0x3C);
        OLED oled(i2c);
        if (!oled.init()) {
            std::cerr << "Failed to initialize OLED display\n";
            return 1;
        }

        SystemInfo sys_info;

        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(1));

            double cpu = sys_info.getCpuUsage();
            double ram = sys_info.getRamUsage();
            double temp = sys_info.getTemperature();
            std::string uptime = sys_info.getUptime();

            oled.clear();
            oled.drawText(0, 2, "RAN Node Monitor");
            for (uint8_t x = 0; x < 128; ++x) {
                oled.set_pixel(x, 11, true);
            }
            oled.drawText(0, 16, "CPU:  " + formatValue(cpu, "%"));
            oled.drawText(0, 28, "RAM:  " + formatValue(ram, "%"));
            oled.drawText(0, 40, "Temp: " + formatValue(temp, " C"));
            oled.drawText(0, 52, "Up: " + (uptime.empty() ? "N/A" : uptime));
            oled.update();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}