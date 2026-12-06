#include <Arduino.h>

#include <elapsedMillis.h>

#include "canController.hpp"
#include "config.hpp"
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
}

void loop() {
    CANController::poll();
    MotorController::poll();
    

   
}