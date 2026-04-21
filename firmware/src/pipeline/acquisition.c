#include <stdio.h>
#include "pico/stdlib.h"
#include "pipeline/acquisition.h"

#include "FreeRTOS.h"
#include "task.h"

#include "drivers/mpu6050.h"
#include "ipc/ipc.h"

#include "data/data_source.h"
#include "queue.h"   // <<< FALTOU ISSO

#define ACCEL_RANGE 0          // ±2g
#define ACQ_PERIOD_MS 200       // 100 Hz

void acquisition_task(void *param) {
    QueueHandle_t out_queue = (QueueHandle_t)param;
    ch1_sample_t mpu_sample;
    ch2_sample_t sin_sample;

    data_source_init();

    while (1) {

        data_source_read(&sin_sample);


        xQueueSend(out_queue, &sin_sample, portMAX_DELAY);

        vTaskDelay(pdMS_TO_TICKS(ACQ_PERIOD_MS));
    }
}
