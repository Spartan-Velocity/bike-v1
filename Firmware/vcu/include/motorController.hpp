#pragma once

#include <elapsedMillis.h>
#include <stdint.h>
#include <cstdint>
#include "canController.hpp"

class MotorController {
    volatile static inline bool paramRecieved = false;
    volatile static inline bool paramOk = false;
    volatile static inline uint16_t expectedAddr = 0;

    volatile static inline bool lockout = true;
    volatile static inline bool enabled = true;

    static inline bool direction = 1;

    static inline uint16_t throttleVoltage;
    static inline uint16_t busCurrent;
    static inline uint16_t dFlux;
    static inline uint16_t qFlux;

    static inline elapsedMillis elapsed{};

    static inline void onFault(const Message& msg);

    static auto getTorque() -> uint16_t;

public:
    static void init();
    static void poll();
};

// The single motor instance, defined (and wired up) in motorController.cpp.
// extern MotorDriver motor;
