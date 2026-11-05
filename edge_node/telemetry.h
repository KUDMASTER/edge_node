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
    // Build the payload WITHOUT the checksum yet
    snprintf(payload, sizeof(payload), "$EN,%u,%.4f,%.2f,%.2f,%u", 
             seq, rms, co, ch4, hazardCode);

    // Calculate XOR checksum of the payload
    uint8_t ck = 0;
    for (char* p = payload; *p; p++) {
      ck ^= (uint8_t)*p;
    }

    // Send the final frame: payload + , + checksum in hex + newline
    uart->print(payload);
    uart->print(",");
    uart->println(ck, HEX);

    // Increment sequence number
    seq++;
  }
};