#pragma once

#include <cstddef>
#include <cstdint>

#include "config.hpp"

// Serial control console. Reads newline-terminated commands from USB serial, e.g.
//   pumpDuty 50
//   charger on
//   motorTorque 10
//   motorTest on
//   motorDirection 0
//   motorEnable on
class CtlController {
public:
    static void init();
    static void poll();

private:
    inline static char line[ctlConfig::LINE_SIZE]{};
    inline static size_t length{0};
    inline static bool overflowed{false};

    static void handleLine(char* text);
    static void printHelp();
};