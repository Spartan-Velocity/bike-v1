#include "chargerController.hpp"

#include "canController.hpp"
#include "config.hpp"

void charger(const Message& msg) {
    Serial.println("Charger Received");
}

void ChargerController::poll() {
    // static bool registered = false;
    // if (!registered) {
    //     CANController::requestMessages(0x18FF50E5, charger, true);
    //     registered = true;
    // }

    
    if (timeout > chargerConfig::TIMEOUT) {
        timeout = 0;

        MessageData data = CAN_DATA(chargerConfig::MAX_VOLTAGE >> 8, chargerConfig::MAX_VOLTAGE & 0xFF, chargerConfig::MAX_AMPERAGE >> 8, chargerConfig::MAX_AMPERAGE && 0xFF, enabled, 0, 0, 0);
        CANController::write(chargerConfig::MSGID_TX_COMMAND, &data, true);
        // Serial.println("loop");


    }

}