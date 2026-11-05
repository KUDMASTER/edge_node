#include "config.h"
#include "scheduler.h"
#include "imu_driver.h"
#include "vibration.h"
#include "classifier.h"
#include "warning.h" // <-- Added

MockImu imu;
ImuSample sample;

Baseline baseline;
MovingAverage maFilter;
RMSWindow rmsFilter;
Threshold vibClassifier(THRESH_VIB_RMS);

void readImuTask() {
  if (imu.read(sample)) {
    float res = calculateResultant(sample.ax, sample.ay, sample.az);
    float corr = baseline.update(res);
    float filtered = maFilter.update(corr);
    float rms = rmsFilter.update(filtered);

    bool isHazard = vibClassifier.update(rms, sample.t);

    // Set the hazard state based on the classifier
    Hazard currentHazard = isHazard ? Hazard::VIB : Hazard::NONE;
    
    // Trigger the physical warning (LED/Buzzer)
    warningSet(currentHazard);

    Serial.print(sample.t);
    Serial.print(",");
    Serial.print(rms, 4);
    Serial.print(",");
    if (isHazard) {
      Serial.println("HAZARD!");
    } else {
      Serial.println("Normal");
    }
  }
}

Task tasks[] = {
  { SAMPLE_PERIOD_MS, 0, readImuTask }
};
const size_t TASK_COUNT = sizeof(tasks) / sizeof(Task);

void setup() {
  Serial.begin(115200);
  warningBegin(); // <-- Initialize the warning module
  imu.begin();
  Serial.println("BOOT: Sprint 3 - Classification + Warning running");
}

void loop() {
  schedulerRun(tasks, TASK_COUNT);
}