# System Monitor

A lightweight C++17 system monitor for Linux and Raspberry Pi. It reads system stats and displays them on a 128×64 SSD1306 OLED screen over I2C (or prints them to the terminal on the `sys_info` branch).

## Branches

- **`sys_info`** — console version (prints stats to stdout every second, works on any Linux PC)
- **`oled`** — Raspberry Pi version (outputs stats to an SSD1306 128×64 OLED via `/dev/i2c-1`, address `0x3C`)

## Stats

- **CPU usage (%)** — read from `/proc/stat`
- **RAM usage (%)** — read from `/proc/meminfo`
- **CPU temperature (°C)** — read from `/sys/class/thermal/thermal_zone0/temp`
- **Uptime (`00d 00h 00m`)** — read from `/proc/uptime`

If a metric cannot be read, it shows `N/A`.

## Requirements

- Linux (Raspberry Pi OS with I2C enabled for the `oled` branch)
- CMake 3.16+
- C++17 compiler (e.g. `g++`)

## Build & Run

```bash
cmake -S . -B build
cmake --build build
./build/monitor
```

Stop with `Ctrl+C`.

On Raspberry Pi (`oled` branch), make sure I2C is enabled (`sudo raspi-config` → Interface Options → I2C) and your user has access to `/dev/i2c-1`.
