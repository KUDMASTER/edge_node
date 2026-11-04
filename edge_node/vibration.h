#pragma once
#include <Arduino.h>
#include "config.h"

// Step 1: Resultant
inline float calculateResultant(float ax, float ay, float az) {
  return sqrtf(ax*ax + ay*ay + az*az);
}

// Step 2: Baseline (removes gravity)
class Baseline {
  float sum = 0;
  uint32_t count = 0;
  bool isCalibrated = false;
  float baseline = 0;
public:
  float update(float res) {
    if (!isCalibrated) {
      sum += res;
      count++;
      if (count >= 250) { // 5 seconds at 50Hz
        baseline = sum / count;
        isCalibrated = true;
      }
      return 0.0f; // Return 0 while calibrating
    }
    return res - baseline;
  }
};

// Step 3: Moving Average
class MovingAverage {
  float buf[MA_WINDOW] = {0};
  uint8_t idx = 0;
  uint8_t filled = 0;
  float sum = 0;
public:
  float update(float x) {
    sum -= buf[idx]; 
    buf[idx] = x;
    sum += x;
    idx = (idx + 1) % MA_WINDOW;
    if (filled < MA_WINDOW) filled++;
    return sum / filled; 
  }
};

// Step 4: RMS Window
class RMSWindow {
  float buf[RMS_WINDOW] = {0};
  uint16_t idx = 0;
  uint16_t filled = 0;
  float sumSq = 0;
public:
  float update(float x) {
    sumSq -= buf[idx] * buf[idx];
    buf[idx] = x;
    sumSq += x * x;
    idx = (idx + 1) % RMS_WINDOW;
    if (filled < RMS_WINDOW) filled++;
    return sqrtf(sumSq / filled);
  }
};