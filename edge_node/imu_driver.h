#pragma once
#include <Arduino.h>
#include <math.h>
#include "config.h"

struct ImuSample {
  float ax, ay, az;
  uint32_t t;
};

class ImuDriver {
public:
  virtual bool begin() = 0;
  virtual bool read(ImuSample& s) = 0;
  virtual ~ImuDriver() {}
};

#if USE_MOCK_SENSORS
class MockImu : public ImuDriver {
  uint32_t t0;
public:
  bool begin() override {
    t0 = millis();
    return true;
  }
  
  bool read(ImuSample& s) override {
    s.t = millis();
    float phase = (s.t - t0) / 1000.0f;
    bool burst = (fmod(phase, 10.0f) < 1.0f); // 1 second burst every 10 seconds
    float base = 0.01f * sinf(2 * PI * 5 * phase); // 5 Hz background
    float kick = burst ? 0.30f * sinf(2 * PI * 30 * phase) : 0.0f;
    
    s.ax = base + kick;
    s.ay = 0.005f;
    s.az = 1.000f; // 1g gravity on Z axis
    return true;
  }
};
#endif