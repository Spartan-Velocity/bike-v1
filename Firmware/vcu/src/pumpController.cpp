#include "pumpController.hpp"

#include <core_pins.h>
#include <usb_serial.h>

#include "config.hpp"
#include "wiring.h"

void PumpController::init() {
    Serial.println("Initalizing Pump Controller");

    pinMode(pumpConfig::PUMP_PWM_PIN, OUTPUT);

    analogWriteResolution(8);
    analogWriteFrequency(pumpConfig::PUMP_PWM_PIN, pumpConfig::PUMP_PWM_FREQUENCY);

    setDuty(0);

    Serial.println("Initalized Pump Controller");
}

void PumpController::setDuty(float percent) {
    if (percent <= 0) {
        analogWrite(pumpConfig::PUMP_PWM_PIN, 0);
        return;
    }
    percent = constrain(percent, pumpConfig::MIN_DUTYCYCLE, 100.0F);
    analogWrite(pumpConfig::PUMP_PWM_PIN, static_cast<int>(percent * 255.0F / 100.0F));
}