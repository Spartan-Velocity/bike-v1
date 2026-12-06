#pragma once

#include <elapsedMillis.h>
#include <stdint.h>
#include <cstdint>
#include "canController.hpp"

struct MotorController {
    volatile static inline bool paramRecieved = false;
    volatile static inline bool paramOk = false;
    volatile static inline uint16_t expectedAddr = 0;

    volatile static inline bool lockout = true;
    volatile static inline bool enabled = true;
    static inline bool direction = 0;

    static inline uint16_t throttleVoltage;
    static inline uint16_t busCurrent;
    static inline uint16_t dFlux;
    static inline uint16_t qFlux;
    static inline uint16_t torque; 
    static inline uint16_t speed = 1000;

    // Resolver / motor feedback (CAN 0x0A5 and 0x0A7). Raw units, see checkResolver().
    volatile static inline uint16_t motorAngle = 0;       // deg x10
    volatile static inline int16_t motorSpeed = 0;        // RPM (signed)
    volatile static inline int16_t elecFreq = 0;          // Hz x10
    volatile static inline int16_t deltaResolverFilt = 0; // deg x10
    volatile static inline int16_t dcBusVoltage = 0;      // V x10
    volatile static inline int16_t outputVoltage = 0;     // V x10
    
    static inline elapsedMillis elapsed{};
    static inline elapsedMillis resolverElapsed{};

    static inline void onFault(const Message& msg);

    static auto getTorque() -> uint16_t;

public:
    static void init();
    static void poll();

  
    static bool speed_test(const Message& msg);
};

// The single motor instance, defined (and wired up) in motorController.cpp.
// extern MotorDriver motor;
