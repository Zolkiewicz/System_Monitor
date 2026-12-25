#include "system_info.hpp"
#include <iostream>
#include <thread>
#include <chrono>

int main() {
    SystemInfo sys_info;
    while (1) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        double CPU_usage = sys_info.getCpuUsage();
        std::cout << CPU_usage << std::endl;
    }


    return 0;
}