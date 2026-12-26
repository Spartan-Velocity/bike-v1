#include "chargerController.hpp"

#include "canController.hpp"
#include "config.hpp"

void charger(const Message& msg) {
    Serial.println("Charger Received");
}

void ChargerController::poll() {    
    if (timeout > chargerConfig::TIMEOUT) {
        timeout = 0;
        
        CANController::requestMessages(0x18FF50E5, charger, true);
        MessageData data = CAN_DATA(chargerConfig::MAX_VOLTAGE >> 8, chargerConfig::MAX_VOLTAGE & 0xFF, chargerConfig::MAX_AMPERAGE >> 8, chargerConfig::MAX_AMPERAGE && 0xFF, enabled, 0, 0, 0);
        CANController::write(chargerConfig::MSGID_TX_COMMAND, &data, true);
        // Serial.println("loop");
    }

}