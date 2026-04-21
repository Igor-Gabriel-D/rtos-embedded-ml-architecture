#include <stdio.h>
#include "pico/stdlib.h"
#include "pipeline/acquisition.h"

#include "FreeRTOS.h"
#include "task.h"

#include "drivers/mpu6050.h"
#include "ipc/ipc.h"

#include "data/data_source.h"
#include "data/data_sink.h"
#include "ml/model_runtime.h"
#include <math.h>

//#define ACCEL_RANGE 0          // ±2g
#define ACQ_PERIOD_MS 200       // 5 Hz (não é 100 Hz)
#define WINDOW_SIZE 7

void pipeline_task(void *param) {

    
    ch1_sample_t mpu_sample;

    float ax_buf[WINDOW_SIZE] = {0};
    float ay_buf[WINDOW_SIZE] = {0};
    float az_buf[WINDOW_SIZE] = {0};

    float input[WINDOW_SIZE][1];
    float output[NUM_CLASSES];

    int filled = 0;

    data_source_init();
    data_sink_init();

    while (1) {
        
        // =========================
        // 1. Leitura do sensor
        // =========================
        data_source_read(&mpu_sample);

        float ax = mpu_sample.ax;
        float ay = mpu_sample.ay;
        float az = mpu_sample.az;

        // =========================
        // 2. Janela deslizante (SHIFT)
        // =========================
        if (filled < WINDOW_SIZE) {
            // ainda enchendo a janela
            ax_buf[filled] = ax;
            ay_buf[filled] = ay;
            az_buf[filled] = az;
            filled++;
        } else {
            // shift para esquerda
            for (int i = 0; i < WINDOW_SIZE - 1; i++) {
                ax_buf[i] = ax_buf[i + 1];
                ay_buf[i] = ay_buf[i + 1];
                az_buf[i] = az_buf[i + 1];
            }

            // nova amostra entra no final
            ax_buf[WINDOW_SIZE - 1] = ax;
            ay_buf[WINDOW_SIZE - 1] = ay;
            az_buf[WINDOW_SIZE - 1] = az;
        }

        // =========================
        // 3. Só roda quando buffer cheio
        // =========================
        if (filled == WINDOW_SIZE) {

            // =========================
            // 4. Montar input (ordem já correta)
            // =========================
            for (int i = 0; i < WINDOW_SIZE; i++) {
                float ax = ax_buf[i];
                float ay = ay_buf[i];
                float az = az_buf[i];

                #define ALPHA 0.9f

                static float gx = 0, gy = 0, gz = 0;

                // estima gravidade
                gx = ALPHA * gx + (1 - ALPHA) * ax;
                gy = ALPHA * gy + (1 - ALPHA) * ay;
                gz = ALPHA * gz + (1 - ALPHA) * az;

                // remove gravidade
                float ax_lin = ax - gx;
                float ay_lin = ay - gy;
                float az_lin = az - gz;

                // magnitude
                //input[i][0] = sqrtf(ax*ax + ay*ay + az*az);
                input[i][0] = sqrtf(ax_lin*ax_lin + ay_lin*ay_lin + az_lin*az_lin);
            }

            // =========================
            // 5. Normalização
            // =========================
            standardize(input);

            // =========================
            // 6. Inferência
            // =========================
            predict(input, output);

            // =========================
            // 7. Argmax
            // =========================
            int pred = 0;
            float max = output[0];

            for (int i = 1; i < NUM_CLASSES; i++) {
                if (output[i] > max) {
                    max = output[i];
                    pred = i;
                }
            }

            // =========================
            // 8. Output
            // =========================
            mpu_sample.pred = pred;
            data_sink_load(&mpu_sample);
        }

        // =========================
        // 9. Delay
        // =========================
        vTaskDelay(pdMS_TO_TICKS(ACQ_PERIOD_MS));
    }
}