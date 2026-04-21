#include "FreeRTOS.h"
#include "task.h"

#include "data/data_source.h"
#include "hardware/gpio.h"

#define LED_B 13

int data_source_init(void) {
    
    return 0;
}

int data_source_read(ch2_sample_t *sample) {
    if (!sample) return -1;
    //mpu6050_read_accel(&sample->ax, &sample->ay, &sample->az, 2);
    sample->x = 1.0f; // Placeholder value

    return 0;
}

void data_source_deinit(void) { }