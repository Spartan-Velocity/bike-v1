#include "canController.hpp"

#include <FlexCAN_T4.h>

#include "config.hpp"

auto CANController::getBus() -> FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16>& {
    static FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16> bus;
    return bus;
};

void CANController::sniffMessage(const Message& msg) {
    Serial.printf("%10lu %c %03lX [%u]", micros(), msg.flags.extended ? 'X' : 'S',
                  static_cast<uint32_t>(msg.id), msg.len);
    for (uint8_t i = 0; i < msg.len; i++) {
        Serial.printf(" %02X", msg.buf[i]);
    }
    Serial.println();
}

void CANController::requestMessages(uint32_t id, _MB_ptr handler, bool extended) {
    auto mailbox = FLEXCAN_MAILBOX(usedMailboxes);

    getBus().setMB(mailbox, RX, extended ? EXT : STD);
    getBus().setMBFilter(ACCEPT_ALL);
    getBus().onReceive(mailbox, handler);
    getBus().enableMBInterrupt(mailbox);

    usedMailboxes++;
}

void CANController::write(uint32_t id, const MessageData* data, bool extended) {
    CAN_message_t msg;
    msg.id = id;
    msg.len = 8;
    msg.flags.extended = extended;
    memcpy(msg.buf, data, 8);

    getBus().write(msg);
}

void CANController::init() {
    Serial.println("Initalizing CAN Controller");

    getBus().begin();
    getBus().setBaudRate(canConfig::CAN_BAUD_RATE);

    // Preserve a TX mailbox always
    transmitBox = FLEXCAN_MAILBOX(usedMailboxes++);
    getBus().setMB(transmitBox, TX);        
    getBus().enableMBInterrupt(transmitBox);

      if (canConfig::canMonitorEnabled) {
        getBus().onReceive(sniffMessage);
        getBus().onTransmit(sniffMessage);

    }

    getBus().events();

    Serial.println("Initalized CAN Controller");
}

void CANController::poll() {
    getBus().events();
}