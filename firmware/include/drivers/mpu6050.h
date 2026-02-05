#ifndef MPU6050_H
#define MPU6050_H

#include "pico/stdlib.h"
#include "hardware/i2c.h"

#define I2C_PORT i2c1
#define SDA_PIN 2
#define SCL_PIN 3

#define MPU6050_ADDR 0x68
#define REG_PWR_MGMT_1 0x6B
#define REG_ACCEL_XOUT_H 0x3B
#define REG_GYRO_XOUT_H  0x43
#define REG_ACCEL_CONFIG 0x1C

typedef struct {
    int32_t ax;
    int32_t ay;
    int32_t az;
} accel_bias_t;

static accel_bias_t accel_bias = {0, 0, 0};


int16_t read_word(uint8_t reg);
void mpu6050_wake();
void mpu6050_set_accel_range(uint8_t range);
void mpu6050_calibrate_accel(uint16_t samples);
void mpu6050_read_accel(float *ax, float *ay, float *az, uint8_t range);

#endif