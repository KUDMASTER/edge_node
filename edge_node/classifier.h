#pragma once
#include <Arduino.h>
#include "config.h"

enum class Hazard { NONE, VIB, CO, CH4, MULTI };

class Threshold {
  float thresh;
  float clearLevel;
  bool active = false;
  bool timerActive = false; // <-- New robust flag
  uint32_t sinceMs = 0;
  const uint32_t MIN_DURATION_MS = 200; 

public:
  Threshold(float t) {
    thresh = t;
    clearLevel = t - (t * HYSTERESIS);
  }

  bool update(float value, uint32_t now) {
    if (!active && value >= thresh) {
      if (!timerActive) { timerActive = true; sinceMs = now; }
      if (now - sinceMs >= MIN_DURATION_MS) {
        active = true; 
        timerActive = false; // Reset timer for clear logic
      }
    } 
    else if (active && value <= clearLevel) {
      if (!timerActive) { timerActive = true; sinceMs = now; }
      if (now - sinceMs >= MIN_DURATION_MS) {
        active = false;
        timerActive = false; 
      }
    } 
    else {
      timerActive = false; // Reset timer if it drops before duration
    }
    return active;
  }
};