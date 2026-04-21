#include <stdio.h>
#include "pico/stdlib.h"
#include "pipeline/inference.h"

#include "FreeRTOS.h"
#include "task.h"

#include "drivers/mpu6050.h"
#include "ipc/ipc.h"

#include "data/data_source.h"
#include "queue.h"   

#include "ml/model_runtime.h"

void inference_task(void *param)
{
    QueueHandle_t *queues = (QueueHandle_t *)param;

    QueueHandle_t q_in  = queues[0];
    QueueHandle_t q_out = queues[1];

    ch2_sample_t sample;
    ch2_sample_t result;

    for (;;)
    {
        if (xQueueReceive(q_in, &sample, portMAX_DELAY))
        {
            // Simula processamento (40 ms)
            vTaskDelay(pdMS_TO_TICKS(40));

            result.x = model_predict(sample.x);

            xQueueSend(q_out, &result, portMAX_DELAY);
        }
    }
}
