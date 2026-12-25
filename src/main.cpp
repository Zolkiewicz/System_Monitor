#include "system_info.hpp"
#include <iostream>
#include <thread>
#include <chrono>

int main() {
    SystemInfo sys_info;
    
    while (1) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        double CPU_usage = sys_info.getCpuUsage();
        double Ram_usage = sys_info.getRamUsage();
        std::cout << "CPU usage: " << CPU_usage << std::endl;
        std::cout << "Ram usage: " << Ram_usage << std::endl;
    }

    return 0;
}