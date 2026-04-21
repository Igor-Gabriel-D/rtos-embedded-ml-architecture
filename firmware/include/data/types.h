#ifndef TYPES_H
#define TYPES_H

/* ===== Tipos ===== */

// MPU6050 IMU sample
typedef struct {
    float ax;
    float ay;
    float az;
    int pred;
} ch1_sample_t;

// Sine wave sample
typedef struct {
    float x;
} ch2_sample_t;

#endif