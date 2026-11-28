#include "gateController.hpp"


void gateController::init() {
    pinMode(gateCommEnable, OUTPUT);
    pinMode(gateDriveEnable, OUTPUT);
    pinMode(gateLedGreen, OUTPUT);
    pinMode(gateLedRed, OUTPUT);
}

void gateController::setHigh(uint8_t gate) {
    digitalWrite(gate, 1);
}


void gateController::setLow(uint8_t gate) {
    digitalWrite(gate, 0);
}
