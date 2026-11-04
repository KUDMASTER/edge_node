#include "config.h"
#include "scheduler.h"
#include "imu_driver.h"
#include "vibration.h"

// Create the mock sensor and our math filters
MockImu imu;
ImuSample sample;

Baseline baseline;
MovingAverage maFilter;
RMSWindow rmsFilter;

void readImuTask() {
  if (imu.read(sample)) {
    // 1. Get Resultant
    float res = calculateResultant(sample.ax, sample.ay, sample.az);
    
    // 2. Remove gravity
    float corr = baseline.update(res);
    
    // 3. Smooth the data
    float filtered = maFilter.update(corr);
    
    // 4. Calculate RMS
    float rms = rmsFilter.update(filtered);

    // Print: Time, Resultant, RMS
    Serial.print(sample.t);
    Serial.print(",");
    Serial.print(res, 3);
    Serial.print(",");
    Serial.println(rms, 4); // 4 decimal places for RMS
  }
}

Task tasks[] = {
  { SAMPLE_PERIOD_MS, 0, readImuTask }
};
const size_t TASK_COUNT = sizeof(tasks) / sizeof(Task);

void setup() {
  Serial.begin(115200);
  imu.begin();
  Serial.println("BOOT: Sprint 2 - Vibration Processing running");
}

void loop() {
  schedulerRun(tasks, TASK_COUNT);
}