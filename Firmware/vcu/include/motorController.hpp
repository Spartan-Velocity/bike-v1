#pragma once

#include <elapsedMillis.h>
#include "canController.hpp"

class MotorController {
    volatile static inline bool paramRecieved = false;
    volatile static inline bool paramOk = false;
    volatile static inline uint16_t expectedAddr = 0;

    volatile static inline bool lockout = true;
    volatile static inline bool enabled = false;

    static inline bool direction = 1;
    static inline uint8_t testTorque = 0;
    static inline bool testEnabled = false;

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

    static void setTestTorque(uint16_t torqueX10);
    static void setTestEnabled(bool on);
    static void setEnable(bool on);
    static void setDirection(bool on);
};

// The single motor instance, defined (and wired up) in motorController.cpp.
// extern MotorDriver motor;
