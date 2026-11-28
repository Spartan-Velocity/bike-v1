#pragma once

#include <elapsedMillis.h>
#include "canController.hpp"

struct gateController {
    bool driver = 0;
    static inline elapsedMillis elapsed{};
    


    static const inline int gateLedGreen = 7;
    static const inline int gateLedRed = 6;
    static const inline int gateDriveEnable = 5;
    static const inline int gateCommEnable = 4;

    static void init();
    static void setHigh(uint8_t gate);
    static void setLow(uint8_t gate);
};