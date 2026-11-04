#pragma once

// ===== HARDWARE MODE =====
#define USE_MOCK_SENSORS 1   // 1 = use fake data, 0 = use real hardware later

// ===== TIMING =====
const uint32_t SAMPLE_PERIOD_MS = 20; // 50 Hz (20ms)

// ==== WINDOW SIZES ===
const uint16_t MA_WINDOW =10;//200MS moving average 
const uint16_t RMS_WINDOW= 25;//500ms RMS window