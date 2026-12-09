#pragma once

#include <HardwareSerial.h>
#include <cstdint>

constexpr uint16_t SERIAL_BAUD = 115200;

namespace canConfig {

constexpr bool canMonitorEnabled = true;

constexpr uint32_t CAN_BAUD_RATE = 500000;

}  // namespace canConfig

namespace motorConfig {

constexpr uint32_t WHEEL_CONTROLLER_CANID = 0x0A0U;

constexpr uint32_t MSGID_TX_COMMAND = WHEEL_CONTROLLER_CANID + 0x20U;  // heartbeat command
constexpr uint32_t MSGID_RT_FAULT = WHEEL_CONTROLLER_CANID + 0x0BU;    // faulted
constexpr uint32_t MSGID_RX_INTERNAL = WHEEL_CONTROLLER_CANID + 0x0AU;  // heartbeat command


constexpr uint32_t MSGID_RT_ANALOG = WHEEL_CONTROLLER_CANID + 0x03U;   // throttle input
constexpr uint32_t MSGID_RT_POSITION = WHEEL_CONTROLLER_CANID + 0x05U; // motor angle / speed / freq / delta resolver
constexpr uint32_t MSGID_RT_VOLTAGE = WHEEL_CONTROLLER_CANID + 0x07U;  // DC bus / output / Vd / Vq voltage
constexpr uint32_t MSGID_RT_CURRENT = WHEEL_CONTROLLER_CANID + 0x06U;  // current input
constexpr uint32_t MSGID_RT_FLUX = WHEEL_CONTROLLER_CANID + 0x08U;     // current input

constexpr uint32_t MSGID_TX_PARAM = WHEEL_CONTROLLER_CANID + 0x21U;  // param request
constexpr uint32_t MSGID_RX_PARAM = WHEEL_CONTROLLER_CANID + 0x22U;  // param response

// Motor controller parameter addresses
constexpr uint16_t PARAM_ID_MOTOR_OVERSPEED = 0x006F;  // Motor_Overspeed, RPM
constexpr uint16_t PARAM_ID_MAX_SPEED = 0x0080;        // Maxspeed, RPM

// clang-format off

constexpr int16_t PARAMS[][2] = {
    {0x0064, 200}, //Iq axis Current Limit x10
    {0x0065, 200}, //Id axis Current Limit x10
    {0x0066, 4000}, //HVDC Limit x10
    {0x0068, 900}, //HVDC Undervolt x10

    {0x00AD, 2}, // Dischrge Enable
    {PARAM_ID_MOTOR_OVERSPEED, 4000}, // Motor_Overspeed RPM
    {PARAM_ID_MAX_SPEED, 4000}, // Maxspeed RPM

    {0x0081, 500}, // Motor torque_limit N*m x10
    {0x0082, 500}, //Regen Torque Limit N*m x10
    {0x00A8, 500}, // Torque Rate Limit N*m x10
    {0x008C, 1}, // Precharge Bypassed (0 NO OR 1 YES)
    {0x008E, 1}, // Run_mode (Torque 0 OR Speed 1)
    {0x008F, 0}, // Inv_cmd_mode (CAN 0 OR VSM 1)

    {0x0070, 500}, // Inverter Overtemp x10
    {0x0098, -380}, // Gamma Adjust x10

    {0x00F1, 12}, //PWM Nominal Freq kHz
    {0x00F6, 12}, // PWM minimum variable Freq kHz
    {0x00F7, 12}, // PWM Max variable Freq kHz
  };

// clang-format on

constexpr uint16_t PARAM_RX_TIMEOUT = 1000;

constexpr uint16_t FAULT_CLEAR_ADDR = 0x0014;

constexpr uint16_t COMMAND_MSG_RATE = 10;

constexpr uint16_t THROTTLE_THRESHOLD = 175;  // raw-count throttle threshold

constexpr uint16_t RESOLVER_CHECK_PERIOD_MS = 100;  // how often checkResolver() prints

constexpr uint8_t TEST_TORQUE = 1;  // test torque value
constexpr uint8_t IQ_CURRENT = 200;
constexpr uint8_t ID_CURRENT = 200;

    
    

}  // namespace motorConfig

namespace pumpConfig {

constexpr uint32_t PUMP_PWM_PIN = 28;

constexpr int PUMP_PWM_FREQUENCY = 1000;  // Max allowed frequency is 1100Hz
constexpr float PUMP_PWM_DUTYCYCLE = 30;  // Min allowed duty cycle is 13%

}  // namespace pumpConfig

namespace displayConfig {

inline auto& NEXTION = Serial4;
constexpr uint32_t DISPLAY_BAUD = 9600;
constexpr uint16_t DISPLAY_TIMEOUT = 5000;

}  // namespace displayConfig


namespace chargerConfig {

    constexpr int TIMEOUT = 1000;

    constexpr uint16_t MAX_VOLTAGE = 2128;   // 0.1 V/bit -> 247.8 V
    constexpr uint16_t MAX_AMPERAGE = 60;   // 0.1 A/bit -> 20.0 A

    constexpr uint32_t MSGID_TX_COMMAND = 0x1806E5F4;

}


namespace gateConfig {

constexpr int gateLedGreen = 7;
constexpr int gateLedRed = 6;
constexpr int gateDriveEnable = 5;
constexpr int gateCommEnable = 4;

}  // namespace gateConfig

static inline auto readU16LE(const uint8_t* p) -> uint16_t {
    return static_cast<uint16_t>(p[0] | (p[1] << 8));
}

static inline auto readS16LE(const uint8_t* p) -> int16_t {
    return static_cast<int16_t>(readU16LE(p));
}

static inline auto readU32LE(const uint8_t* p) -> uint32_t {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}