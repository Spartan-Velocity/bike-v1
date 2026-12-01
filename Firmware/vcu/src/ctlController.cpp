#include "ctlController.hpp"

#include <Arduino.h>

#include "config.hpp"
#include "motorController.hpp"
#include "pumpController.hpp"

void CtlController::poll() {
    static String buffer;

    while (Serial.available() > 0) {
        char c = Serial.read();
        if (c != '\n') {
            buffer += c;
            if (buffer.length() > 64) {
                buffer = "";
            }
            continue;
        }

        String line = buffer;
        buffer = "";
        line.trim();

        int space = line.indexOf(' ');
        String cmd = space < 0 ? line : line.substring(0, space);
        String arg = space < 0 ? "" : line.substring(space + 1);

        float value = arg.toFloat();
        bool on = arg == "on";

        if (cmd == "pumpDuty") {
            PumpController::setDuty(value);
        } else if (cmd == "motorTorque") {
            MotorController::setTestTorque(value * 10);
        } else if (cmd == "charger") {
            // TODO: add charger logic
        } else if (cmd == "motorTest") {
            MotorController::setTestEnabled(on);
        } else {
            Serial.println("unknown command");
            continue;
        }

        Serial.printf("ok: %s %s\n", cmd.c_str(), arg.c_str());
    }
}