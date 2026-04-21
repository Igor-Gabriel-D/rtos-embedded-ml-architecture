#include "FreeRTOS.h"
#include "task.h"

#include "drivers/mpu6050.h"
#include "data/data_source.h"
#include "hardware/gpio.h"

#define LED_B 13

int data_source_init(void) {
    mpu6050_wake();
    mpu6050_set_accel_range(2);
    mpu6050_calibrate_accel(500);
    gpio_init(LED_B);
    gpio_set_dir(LED_B, GPIO_OUT);
    gpio_put(LED_B, 1);
    
    return 0;
}

int data_source_read(ch1_sample_t *sample) {
    if (!sample) return -1;
    mpu6050_read_accel(&sample->ax, &sample->ay, &sample->az, 2);

    return 0;
}

void data_source_deinit(void) { }