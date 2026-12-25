#ifndef SYSTEM_INFO_HPP
#define SYSTEM_INFO_HPP

#include <string>

class SystemInfo {
    public:
        SystemInfo();
        double getCpuUsage();
        double getRamUsage();
        double getTemperature();
        std::string getUptime();
    private:
        unsigned long long prev_total_ = 0;
        unsigned long long prev_idle_ = 0;
        bool has_prev_ = false;
};

#endif