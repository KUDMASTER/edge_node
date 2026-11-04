#include "config.h"
#include "scheduler.h"
#include "imu_driver.h"

// Create a mock sensor object
MockImu imu;
ImuSample sample;

// This function runs every 20ms (50 Hz)
void readImuTask() {
  if (imu.read(sample)) {
    // Print: Time, X, Y, Z
    Serial.print(sample.t);
    Serial.print(",");
    Serial.print(sample.ax, 3);
    Serial.print(",");
    Serial.print(sample.ay, 3);
    Serial.print(",");
    Serial.println(sample.az, 3);
  }
}

// Define our tasks for the scheduler
Task tasks[] = {
  { SAMPLE_PERIOD_MS, 0, readImuTask }
};
const size_t TASK_COUNT = sizeof(tasks) / sizeof(Task);

void setup() {
  Serial.begin(115200);
  imu.begin();
  Serial.println("BOOT: Sprint 1 - Scheduler and Mock IMU running");
}

void loop() {
  // This runs continuously without blocking
  schedulerRun(tasks, TASK_COUNT);
}