#include <Arduino.h>

#include <elapsedMillis.h>

#include "canController.hpp"
#include "config.hpp"
#include "displayController.hpp"
#include "gateController.hpp"
#include "motorController.hpp"
#include "pumpController.hpp"

namespace {

void initSerial() {
    elapsedMillis timeout{};
    Serial.begin(SERIAL_BAUD);

    while (!Serial && timeout < 3000) {
    }
    Serial.println("Serial Initalized");
}

}  // namespace

void setup() {
    initSerial();

    CANController::init();
    MotorController::init();
    PumpController::init();
    GateController::init();

    DisplayController::init();
    DisplayController::writeVal("page0.loaded", 1);
}

void loop() {
    CANController::poll();
    MotorController::poll();
}