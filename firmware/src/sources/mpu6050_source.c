#include "FreeRTOS.h"
#include "task.h"

#include "drivers/mpu6050.h"
#include "data/data_source.h"

int data_source_init(void) {
    mpu6050_wake();
    mpu6050_set_accel_range(2);
    mpu6050_calibrate_accel(500);
    return 0;
}

int data_source_read(imu_sample_t *sample) {
    if (!sample) return -1;
    mpu6050_read_accel(&sample->ax, &sample->ay, &sample->az, 2);
    return 0;
}

void data_source_deinit(void) { }