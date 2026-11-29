#include "config.h"
#include "scheduler.h"
#include "imu_driver.h"
#include "gas_driver.h"
#include "vibration.h"
#include "classifier.h"
#include "warning.h"
#include "logger.h"
#include "telemetry.h"
#include "esp_task_wdt.h"

MockImu imu;
MockGas gasSensor;
ImuSample sample;
GasSample gas;

Baseline baseline;
MovingAverage maFilter;
RMSWindow rmsFilter;

Threshold vibClassifier(THRESH_VIB_RMS);
Threshold coClassifier(THRESH_CO_PPM);
Threshold ch4Classifier(THRESH_CH4_PCTV);

SerialSink serialSink;
Logger logger(&serialSink);
Telemetry telemetry(&Serial2); // Use &Serial if testing on USB monitor!

// Global state
float latestRms = 0.0;
float latestCO = 0.0;
float latestCH4 = 0.0;
bool vibHazard = false;
bool coHazard = false;
bool ch4Hazard = false;
Hazard currentHazard = Hazard::NONE;

// Helper to combine states
void updateOverallHazard() {
  int activeCount = vibHazard + coHazard + ch4Hazard;
  if (activeCount == 0) currentHazard = Hazard::NONE;
  else if (activeCount > 1) currentHazard = Hazard::MULTI;
  else if (vibHazard) currentHazard = Hazard::VIB;
  else if (coHazard) currentHazard = Hazard::CO;
  else if (ch4Hazard) currentHazard = Hazard::CH4;

  warningSet(currentHazard);
}

// --- TASK 1: Read & Classify Vibration (50 Hz) ---
void readImuTask() {
  if (imu.read(sample)) {
    float res = calculateResultant(sample.ax, sample.ay, sample.az);
    float corr = baseline.update(res);
    float filtered = maFilter.update(corr);
    latestRms = rmsFilter.update(filtered);
    
    // Classify Vibration HERE at 50Hz!
    vibHazard = vibClassifier.update(latestRms, millis());
    updateOverallHazard();
  }
}

// --- TASK 2: Read Gas & Classify Gases (1 Hz) ---
void gasAndClassifyTask() {
  if (gasSensor.read(gas)) {
    latestCO = gas.co_ppm;
    latestCH4 = gas.ch4_pct;
  }
  
  // Classify gases at 1Hz
  coHazard = coClassifier.update(latestCO, millis());
  ch4Hazard = ch4Classifier.update(latestCH4, millis());
  updateOverallHazard();
}

// --- TASK 3: Log to Serial CSV (1 Hz) ---
void logTask() {
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "rec,%lu,%.4f,%.2f,%.2f,%d", 
           millis(), latestRms, latestCO, latestCH4, (int)currentHazard);
  logger.log(buffer);
}

// --- TASK 4: Send Telemetry (1 Hz) ---
void telemetryTask() {
  telemetry.send(latestRms, latestCO, latestCH4, (uint8_t)currentHazard);
}

Task tasks[] = {
  { SAMPLE_PERIOD_MS, 0, readImuTask },
  { GAS_PERIOD_MS, 0, gasAndClassifyTask },
  { LOG_PERIOD_MS, 0, logTask },
  { TELEM_PERIOD_MS, 0, telemetryTask }
};
const size_t TASK_COUNT = sizeof(tasks) / sizeof(Task);

void setup() {
  Serial.begin(115200);

  esp_task_wdt_deinit(); 
  esp_task_wdt_config_t wdt_config = { .timeout_ms = 5000, .idle_core_mask = 1 << 0, .trigger_panic = true };
  esp_task_wdt_init(&wdt_config);
  esp_task_wdt_add(NULL);

  warningBegin(); 
  imu.begin();
  gasSensor.begin();
  telemetry.begin(); 

  Serial.println("BOOT: Sprint 6 (Fixed) - Full Pipeline Integration Running");
}

void loop() {
  schedulerRun(tasks, TASK_COUNT);
  esp_task_wdt_reset(); 
}