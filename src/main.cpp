#include "system_info.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <cmath>

int main() {
    SystemInfo sys_info;

    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));

        double CPU_usage = sys_info.getCpuUsage();
        double Ram_usage = sys_info.getRamUsage();
        double CPU_temp  = sys_info.getTemperature();
        std::string Uptime = sys_info.getUptime();

        if (std::isnan(CPU_usage)) {
            std::cout << "CPU usage: N/A" << std::endl;
        } else {
            std::cout << "CPU usage: " << CPU_usage << "%" << std::endl;
        }

        if (std::isnan(Ram_usage)) {
            std::cout << "Ram usage: N/A" << std::endl;
        } else {
            std::cout << "Ram usage: " << Ram_usage << "%" << std::endl;
        }

        if (std::isnan(CPU_temp)) {
            std::cout << "CPU temp: N/A" << std::endl;
        } else {
            std::cout << "CPU temp: " << CPU_temp << " C" << std::endl;
        }

        if (Uptime.empty()) {
            std::cout << "Uptime: N/A" << std::endl;
        } else {
            std::cout << "Uptime: " << Uptime << std::endl;
        }
    }

    return 0;
}