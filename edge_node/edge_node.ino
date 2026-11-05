#include "config.h"
#include "scheduler.h"
#include "imu_driver.h"
#include "vibration.h"
#include "classifier.h"
#include "warning.h"
#include "logger.h"

MockImu imu;
ImuSample sample;
Baseline baseline;
MovingAverage maFilter;
RMSWindow rmsFilter;
Threshold vibClassifier(THRESH_VIB_RMS);

SerialSink serialSink;
Logger logger(&serialSink);

// Global variables to hold the latest state for the logger
float latestRms = 0.0;
bool latestHazard = false;

// --- TASK 1: Runs at 50 Hz (Every 20ms) ---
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

// --- TASK 2: Runs at 1 Hz (Every 1000ms) ---
void logTask() {
  char buffer[64];
  // Format: rec,time_ms,rms,hazard_code (1 = hazard, 0 = normal)
  // We use %lu for unsigned long and %.4f for floats
  snprintf(buffer, sizeof(buffer), "rec,%lu,%.4f,%d", 
           millis(), latestRms, latestHazard ? 1 : 0);
           
  logger.log(buffer);
}

Task tasks[] = {
  { SAMPLE_PERIOD_MS, 0, readImuTask },
  { LOG_PERIOD_MS, 0, logTask }
};
const size_t TASK_COUNT = sizeof(tasks) / sizeof(Task);

void setup() {
  Serial.begin(115200);
  warningBegin(); 
  imu.begin();
  Serial.println("BOOT: Sprint 4 - CSV Data Logging running");
  Serial.println("rec,time_ms,rms,hazard");
}

void loop() {
  schedulerRun(tasks, TASK_COUNT);
}