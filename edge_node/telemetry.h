#pragma once
#include <Arduino.h>
#include "config.h"

class Telemetry {
  uint16_t seq = 0;
  HardwareSerial* uart;

public:
  Telemetry(HardwareSerial* serialPort) : uart(serialPort) {}

  void begin() {
    if (uart != &Serial ){
      uart->begin(115200, SERIAL_8N1, TELEM_RX_PIN, TELEM_TX_PIN);
    }
  }

  void send(float rms, float co, float ch4, uint8_t hazardCode) {
    char payload[64];
    snprintf(payload, sizeof(payload), "$EN,%u,%.4f,%.2f,%.2f,%u", 
             seq, rms, co, ch4, hazardCode);

    uint8_t ck = 0;
    for (char* p = payload; *p; p++) {
      ck ^= (uint8_t)*p;
    }

    uart->print(payload);
    uart->print(",");
    // Pad with leading zero if checksum is less than 16
    if (ck < 16) uart->print("0"); 
    uart->println(ck, HEX);

    seq++;
  }
};