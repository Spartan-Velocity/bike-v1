#include "motorController.hpp"

#include <elapsedMillis.h>

#include "canController.hpp"
#include "config.hpp"

void MotorController::init() {
    Serial.println("Initalizing Motor Controller");

    CANController::requestMessages(
        motorConfig::MSGID_RX_PARAM, [](const Message& msg) -> void {
            uint16_t addr = readU16LE(&msg.buf[0]);
            uint32_t val = readU32LE(&msg.buf[4]);
            Serial.printf("Param 0x%04X = %lu\n", addr, val);

            if (readU16LE(&msg.buf[0]) != expectedAddr) {
                return;
            }
            paramOk = (msg.buf[2] == 1);
            paramRecieved = true;
        });

    CANController::requestMessages(motorConfig::MSGID_RT_FAULT, onFault);

    CANController::requestMessages(
        motorConfig::MSGID_RT_ANALOG, [](const Message& msg) -> void {
            throttleVoltage = readU16LE(&msg.buf[0]) & 0x3FF;
        });

    CANController::requestMessages(
        motorConfig::MSGID_RT_CURRENT, [](const Message& msg) -> void {
            throttleVoltage = readU16LE(&msg.buf[6]);
        });

    CANController::requestMessages(
        motorConfig::MSGID_RT_FLUX, [](const Message& msg) -> void {
            dFlux = readU16LE(&msg.buf[0]);
            qFlux = readU16LE(&msg.buf[2]);
        });

    CANController::requestMessages(
        motorConfig::MSGID_RT_TEMP, [](const Message& msg) -> void {
            (void)readU16LE(&msg.buf[4]);  // TODO: pass to display
        });

    CANController::requestMessages(
        motorConfig::MSGID_RT_SPEED, [](const Message& msg) -> void {
            (void)readU16LE(&msg.buf[2]);  // TODO: pass to display
        });

    for (const auto& param : motorConfig::PARAMS) {
        MessageData data = CAN_DATA(param[0] & 0xFF, param[0] >> 8, 1, 0, param[1] & 0xFF, param[1] >> 8, 0, 0);

        paramRecieved = false;
        paramOk = false;
        expectedAddr = param[0];
        CANController::write(motorConfig::MSGID_TX_PARAM, &data);

        elapsedMillis timeout{};
        while (!paramRecieved && timeout < motorConfig::PARAM_RX_TIMEOUT) {
            CANController::poll();
        }

        if (!paramRecieved) {
            Serial.printf("param %u timeout\n", param[0]);
        }
        if (!paramOk) {
            Serial.printf("param %u failed\n", param[0]);
        }
    }

    elapsed = 0;
    Serial.println("Initalized Motor Controller");
}

auto MotorController::getTorque() -> uint16_t {
    (void)busCurrent;
    (void)throttleVoltage;
    (void)dFlux;
    (void)qFlux;

    uint16_t torqueOut = 0; // TODO: add torque calculation

    return torqueOut;
}

void MotorController::poll() {
    auto torque = testEnabled ? testTorque : getTorque();

    bool disable = lockout || !enabled;

    auto torqueOut = !disable ? torque : 0;

    MessageData data = CAN_DATA(torqueOut & 0xFF, torqueOut >> 8, 0, 0, direction, 2, 1.5 * torqueOut, 0);

    CANController::write(motorConfig::MSGID_TX_COMMAND, &data);

    lockout = false;
}

void MotorController::onFault(const Message& msg) {
    auto runFault = readU32LE(&msg.buf[4]);

    if (!runFault) {
        return;
    }
    if (runFault & 0x00000400) {
        Serial.println("Under Voltage Error");

        enabled = false;
    }
    if (runFault & 0x00000100) {
        Serial.println("Hardware Gate Fault");
        lockout = true;
    }

    if (runFault & 0x40000000) {
        Serial.println("Resolver Not Connected");
    }
    if (runFault & 0x00000002) {
        Serial.println("Over-Current Fault");
    }
    if (runFault & 0x00000800) {
        Serial.println("CAN Command Message Lost");
    }
    if (runFault & 0x00000020) {
        Serial.println("Accelerator Input Open");
    }

    MessageData data = CAN_DATA(motorConfig::FAULT_CLEAR_ADDR, 0, 1, 0, 0, 0, 0, 0);
    CANController::write(motorConfig::MSGID_TX_PARAM, &data);
}

void MotorController::setTestTorque(uint16_t torqueX10) {
    testTorque = torqueX10;
}
void MotorController::setTestEnabled(bool on) {
    testEnabled = on;
}
void MotorController::setEnable(bool on) {
    enabled = on;
}
void MotorController::setDirection(bool on) {
    direction = on;
}
