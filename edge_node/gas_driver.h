#pragma once
#include <Arduino.h>
#include "config.h"

struct GasSample {
  float co_ppm;
  float ch4_pct;
  uint32_t t;
};

class GasDriver {
public:
  virtual bool begin() = 0;
  virtual bool read(GasSample& s) = 0;
  virtual ~GasDriver() {}
};

#if USE_MOCK_SENSORS
class MockGas : public GasDriver {
  uint32_t t0;
public:
  bool begin() override {
    t0 = millis();
    return true;
  }

  bool read(GasSample& s) override {
    s.t = millis();
    float phase = (s.t - t0) / 1000.0f;
    int cycle = (int)(phase / 10.0f) % 3; // 3 phases of 10s each

    if (cycle == 0) {
      // Safe
      s.co_ppm = 5.0;
      s.ch4_pct = 0.1;
    } else if (cycle == 1) {
      // CO Hazard (MQ-7)
      s.co_ppm = 35.0;
      s.ch4_pct = 0.1;
    } else {
      // CH4 Hazard (MQ-4)
      s.co_ppm = 5.0;
      s.ch4_pct = 1.5;
    }
    return true;
  }
};
#endif