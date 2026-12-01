#include "gateController.hpp"
#include "config.hpp"

void GateController::init() {
    pinMode(gateConfig::gateCommEnable, OUTPUT);
    pinMode(gateConfig::gateDriveEnable, OUTPUT);
    pinMode(gateConfig::gateLedGreen, OUTPUT);
    pinMode(gateConfig::gateLedRed, OUTPUT);
}

void GateController::setHigh(uint8_t gate) {
    digitalWrite(gate, 1);
}

void GateController::setLow(uint8_t gate) {
    digitalWrite(gate, 0);
}
