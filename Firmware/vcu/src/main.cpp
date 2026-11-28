#include <Arduino.h>

#include <elapsedMillis.h>
#include "pumpController.hpp"
#include "canController.hpp"
#include "displayController.hpp"
#include "motorController.hpp"
#include "gateController.hpp"

namespace {

void initSerial() {
    elapsedMillis timeout{};
    Serial.begin(115200);

    while (!Serial && timeout < 3000) {
    }
    Serial.println("Serial Initalized");
}

}  // namespace

void setup() {
    initSerial();

    CANController::init();
    // MotorController::init();
    PumpController::init();
    gateController::init();
    // DisplayController::writeVal("loaded", 1);
}

void loop() {
    CANController::poll();
    // MotorController::poll();
}