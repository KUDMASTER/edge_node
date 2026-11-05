#include "config.h"
#include "scheduler.h"
#include "imu_driver.h"
#include "vibration.h"
#include "classifier.h"
#include "warning.h"
#include "logger.h"
#include "telemetry.h"
#include "esp_task_wdt.h" // Include the ESP32 Watchdog library

MockImu imu;
ImuSample sample;
Baseline baseline;
MovingAverage maFilter;
RMSWindow rmsFilter;
Threshold vibClassifier(THRESH_VIB_RMS);

SerialSink serialSink;
Logger logger(&serialSink);

// Use Serial2 for RS485 telemetry
Telemetry telemetry(&Serial2);

float latestRms = 0.0;
bool latestHazard = false;

// --- TASK 1: Read & Process (50 Hz) ---
void readImuTask() {
  if (imu.read(sample)) {
    float res = calculateResultant(sample.ax, sample.ay, sample.az);
    float corr = baseline.update(res);
    float filtered = maFilter.update(corr);
    latestRms = rmsFilter.update(filtered);

    latestHazard = vibClassifier.update(latestRms, sample.t);
    Hazard currentHazard = latestHazard ? Hazard::VIB : Hazard::NONE;
    warningSet(currentHazard);
  }
}

// --- TASK 2: Log to Serial CSV (1 Hz) ---
void logTask() {
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "rec,%lu,%.4f,%d", 
           millis(), latestRms, latestHazard ? 1 : 0);
  logger.log(buffer);
}

// --- TASK 3: Send Telemetry over Serial2 (1 Hz) ---
void telemetryTask() {
  // We pass 0.0 for CO and CH4 for now (placeholders)
  telemetry.send(latestRms, 0.0, 0.0, latestHazard ? 1 : 0);
}

Task tasks[] = {
  { SAMPLE_PERIOD_MS, 0, readImuTask },
  { LOG_PERIOD_MS, 0, logTask },
  { TELEM_PERIOD_MS, 0, telemetryTask }
};
const size_t TASK_COUNT = sizeof(tasks) / sizeof(Task);

void setup() {
  Serial.begin(115200);

  // --- NEW WATCHDOG SETUP FOR CORE v3.x ---
  // 1. De-initialize the watchdog (it is enabled by default)
  esp_task_wdt_deinit(); 

  // 2. Create the configuration structure
  esp_task_wdt_config_t wdt_config = {
    .timeout_ms = 5000,      // 5 second timeout
    .idle_core_mask = 1 << 0, // Monitor core 0
    .trigger_panic = true    // Reboot on timeout
  };

  // 3. Initialize with the structure and add the main task
  esp_task_wdt_init(&wdt_config);
  esp_task_wdt_add(NULL);
  // ----------------------------------------

  warningBegin(); 
  imu.begin();
  telemetry.begin(); // Start Serial2

  Serial.println("BOOT: Sprint 5 - Telemetry + Watchdog running");
}

void loop() {
  schedulerRun(tasks, TASK_COUNT);
  
  // Feed the watchdog to prevent a reboot
  esp_task_wdt_reset(); 
}