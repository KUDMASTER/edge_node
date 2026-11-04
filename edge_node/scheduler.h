#pragma once
#include <Arduino.h>

struct Task {
  uint32_t periodMs;
  uint32_t lastRun;
  void (*fn)(void);
};

inline void schedulerRun(Task* tasks, size_t count) {
  uint32_t now = millis();
  for (size_t i = 0; i < count; i++) {
    if (now - tasks[i].lastRun >= tasks[i].periodMs) {
      tasks[i].lastRun = now;
      tasks[i].fn();
    }
  }
}