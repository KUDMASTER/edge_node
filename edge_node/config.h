#pragma once

// ===== HARDWARE MODE =====
#define USE_MOCK_SENSORS 1   // 1 = use fake data, 0 = use real hardware later

// ===== TIMING =====
const uint32_t SAMPLE_PERIOD_MS = 20; // 50 Hz (20ms)

// ===== WINDOW SIZES =====
const uint16_t MA_WINDOW = 10;   // 200ms moving average
const uint16_t RMS_WINDOW = 25;  // 500ms RMS window

// ===== THRESHOLDS =====
#define THRESH_VIB_RMS 0.0150  // Hazard trigger level
#define HYSTERESIS 0.10        // 10% below threshold to clear

// ===== PINS =====
#define PIN_LED_HAZARD 2       // Onboard LED on most ESP32 dev boards


// ===== LOGGING =====
const uint32_t LOG_PERIOD_MS = 1000; // Log once per second

// ===== TELEMETRY =====
const uint32_t TELEM_PERIOD_MS = 1000; // Send packet every 1s
#define TELEM_RX_PIN 16
#define TELEM_TX_PIN 17

// ===== GAS SETTINGS =====
const uint32_t GAS_PERIOD_MS = 1000; // Read gas every 1 second
#define THRESH_CO_PPM 25.0    // Trigger hazard above 25 ppm
#define THRESH_CH4_PCTV 1.0   // Trigger hazard above 1.0 %v/v

