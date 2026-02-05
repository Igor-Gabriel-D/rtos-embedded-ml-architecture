#include "drivers/mpu6050.h"

int16_t read_word(uint8_t reg) {
    uint8_t buf[2];
    i2c_write_blocking(I2C_PORT, MPU6050_ADDR, &reg, 1, true);
    i2c_read_blocking(I2C_PORT, MPU6050_ADDR, buf, 2, false);
    return (int16_t)((buf[0] << 8) | buf[1]);
}

void mpu6050_wake() {
    uint8_t buf[2] = {REG_PWR_MGMT_1, 0x00};
    i2c_write_blocking(I2C_PORT, MPU6050_ADDR, buf, 2, false);
}

void mpu6050_set_accel_range(uint8_t range) {
    // range = 0: ±2g, 1: ±4g, 2: ±8g, 3: ±16g
    uint8_t value = range << 3;
    uint8_t buf[2] = {REG_ACCEL_CONFIG, value};
    i2c_write_blocking(I2C_PORT, MPU6050_ADDR, buf, 2, false);
}

void mpu6050_calibrate_accel(uint16_t samples) {
    int32_t sum_x = 0;
    int32_t sum_y = 0;
    int32_t sum_z = 0;

    for (uint16_t i = 0; i < samples; i++) {
        sum_x += read_word(REG_ACCEL_XOUT_H);
        sum_y += read_word(REG_ACCEL_XOUT_H + 2);
        sum_z += read_word(REG_ACCEL_XOUT_H + 4);

        sleep_ms(5); // pequeno delay entre leituras
    }

    accel_bias.ax = sum_x / samples;
    accel_bias.ay = sum_y / samples;
    accel_bias.az = sum_z / samples;
}


void mpu6050_read_accel(float *ax, float *ay, float *az, uint8_t range) {
    float modifier;
    switch (range) {
        case 0: modifier = 16384.0; break; // +-2
        case 1: modifier = 8192.0; break;
        case 2: modifier = 4096.0; break;
        case 3: modifier = 2048.0; break;
        default: modifier = 16384.0; break;
    }

    int16_t raw_ax = read_word(REG_ACCEL_XOUT_H) - accel_bias.ax;
    int16_t raw_ay = read_word(REG_ACCEL_XOUT_H + 2) - accel_bias.ay;
    int16_t raw_az = read_word(REG_ACCEL_XOUT_H + 4) - accel_bias.az;

    *ax = raw_ax / modifier;
    *ay = raw_ay / modifier;
    *az = raw_az / modifier;
}