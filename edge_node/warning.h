#pragma once
#include <Arduino.h>
#include "config.h"
#include "classifier.h"

inline void warningBegin() {
  pinMode(PIN_LED_HAZARD, OUTPUT);
  digitalWrite(PIN_LED_HAZARD, LOW); // Turn off initially
}

inline void warningSet(Hazard state) {
  if (state == Hazard::NONE) {
    digitalWrite(PIN_LED_HAZARD, LOW);  // LED off
  } else {
    digitalWrite(PIN_LED_HAZARD, HIGH); // LED on
  }
}
