#pragma once
#include <Arduino.h>

// The interface (Pluggable Sink)
class LogSink {
public:
  virtual bool write(const char* line) = 0;
};

// The Serial implementation
class SerialSink : public LogSink {
public:
  bool write(const char* line) override {
    Serial.println(line);
    return true;
  }
};

// A wrapper that allows us to easily swap sinks later (e.g., SD card)
class Logger {
  LogSink* sink;
public:
  Logger(LogSink* s) : sink(s) {}
  
  void log(const char* line) {
    if (sink) {
      sink->write(line);
    }
  }
};