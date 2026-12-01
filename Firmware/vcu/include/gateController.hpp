#pragma once

#include <elapsedMillis.h>

class GateController {
private:
    bool driver = 0;
    static inline elapsedMillis elapsed{};

public:
    static void init();
    static void setHigh(uint8_t gate);
    static void setLow(uint8_t gate);
};