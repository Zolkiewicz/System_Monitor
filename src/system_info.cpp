#include "system_info.hpp"
#include <fstream> 
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>

struct CPU_stats {
    std::string cpu;
    unsigned long long user = 0;
    unsigned long long nice = 0;
    unsigned long long system = 0;
    unsigned long long idle = 0;
    unsigned long long iowait = 0;
    unsigned long long irq = 0;
    unsigned long long softirq = 0;
    unsigned long long steal = 0;
    unsigned long long guest = 0;
};

/*** Internal types & helpers ***/

unsigned long long sum_CPU_stats(const CPU_stats& stats) {
    unsigned long long sum = 0;
    sum += stats.user;
    sum += stats.nice;
    sum += stats.system;
    sum += stats.idle;
    sum += stats.iowait;
    sum += stats.irq;
    sum += stats.softirq;
    sum += stats.steal;

    return sum;
}

void read_CPU_stats(const std::string& stat_text, CPU_stats& stats) {
    std::istringstream stream(stat_text);
    stream >> stats.cpu >> stats.user >> 
        stats.nice >> stats.system >> 
        stats.idle >> stats.iowait >> 
        stats.irq >> stats.softirq >> 
        stats.steal >> stats.guest;
}

/*** SystemInfo implementation ***/

SystemInfo::SystemInfo()
{
    getCpuUsage();
}

double SystemInfo::getCpuUsage()
{
    std::string stat_text;
    std::ifstream stat_file("/proc/stat");
    
    if (!stat_file) return std::numeric_limits<double>::quiet_NaN();
    
    std::getline(stat_file, stat_text);

    CPU_stats stats;
    read_CPU_stats(stat_text, stats);

    unsigned long long current_total = sum_CPU_stats(stats);
    unsigned long long current_idle = stats.idle + stats.iowait;

    if (!has_prev_) {
        prev_total_ = current_total;
        prev_idle_ = current_idle;
        has_prev_ = true;
        return 0.0;
    }

    unsigned long long total_diff = current_total - prev_total_;
    unsigned long long idle_diff = current_idle - prev_idle_;

    prev_total_ = current_total;
    prev_idle_ = current_idle;

    if (total_diff == 0) {
        return 0.0;
    }

    return 100.0 * (1.0 - (static_cast<double>(idle_diff) / total_diff));
}

double SystemInfo::getRamUsage()
{
    std::string stat_text;
    std::ifstream stat_file("/proc/meminfo");

    if (!stat_file) return std::numeric_limits<double>::quiet_NaN();

    std::string buffer;
    double stats[3] = {0.0, 0.0, 0.0};

    for (int i = 0; i < 3; i++) {
        std::getline(stat_file, stat_text);
        std::istringstream stream(stat_text);
        stream >> buffer >> stats[i];
    }

    // stats[0] = MemTotal, stats[2] = MemAvailable
    if (stats[0] == 0.0) return std::numeric_limits<double>::quiet_NaN();
    return 100.0 * (stats[0] - stats[2]) / stats[0];
}

double SystemInfo::getTemperature()
{
    std::ifstream temp_file("/sys/class/thermal/thermal_zone0/temp");

    if (!temp_file) return std::numeric_limits<double>::quiet_NaN();
    double temp_millic = 0.0;
    if (!(temp_file >> temp_millic)) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return temp_millic / 1000.0;
}

std::string SystemInfo::getUptime()
{
    // 00d 00h 00m
    std::ifstream uptime_file("/proc/uptime");

    if (!uptime_file) return "";
    double uptime_sec = 0.0;
    if (!(uptime_file >> uptime_sec)) return "";

    long long total_minutes = static_cast<long long>(uptime_sec) / 60;
    long long days = total_minutes / (60 * 24);
    long long hours = (total_minutes % (60 * 24)) / 60;
    long long minutes = total_minutes % 60;

    std::ostringstream out;
    out << std::setfill('0')
        << std::setw(2) << days << "d "
        << std::setw(2) << hours << "h "
        << std::setw(2) << minutes << "m";

    return out.str();
}
