#pragma once

#include <elapsedMillis.h>

struct GateController {

    bool driver = 0;
    static inline elapsedMillis elapsed{};
    static void init();
    static void setHigh(uint8_t gate);
    static void setLow(uint8_t gate);

};