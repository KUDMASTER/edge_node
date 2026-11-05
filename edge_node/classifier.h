#pragma once
#include <Arduino.h>
#include "config.h"

enum class Hazard { NONE, VIB, CO, CH4, MULTI };

class Threshold {
  float thresh;
  float clearLevel;
  bool active = false;
  uint32_t sinceMs = 0;
  const uint32_t MIN_DURATION_MS = 200; // Must persist for 200ms

public:
  Threshold(float t) {
    thresh = t;
    clearLevel = t - (t * HYSTERESIS);
  }

  bool update(float value, uint32_t now) {
    if (!active && value >= thresh) {
      if (sinceMs == 0) sinceMs = now; // Start timer
      if (now - sinceMs >= MIN_DURATION_MS) {
        active = true; 
        sinceMs = now; // Reset timer for clear logic
      }
    } 
    else if (active && value <= clearLevel) {
      if (sinceMs == 0) sinceMs = now;
      if (now - sinceMs >= MIN_DURATION_MS) {
        active = false;
        sinceMs = 0; 
      }
    } 
    else {
      sinceMs = 0; // Reset timer if it drops below threshold before duration is met
    }
    return active;
  }
};