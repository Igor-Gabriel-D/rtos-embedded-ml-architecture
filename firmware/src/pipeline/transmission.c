#include "FreeRTOS.h"

#include "task.h"
#include "pipeline/transmission.h"

#include "data/data_sink.h"

#include "queue.h"   // <<< FALTOU ISSO

#include "stdio.h"
#include "pico/stdlib.h"

void transmission_task(void *param) {
    QueueHandle_t in_queue = (QueueHandle_t)param;
    imu_sample_t sample;

    data_sink_init();

    for (;;) {
        /* BLOQUEIA até alguém enviar dado */
        //printf("debug ok\n");
        if (xQueueReceive(in_queue, &sample, portMAX_DELAY)) {

            /* CHAMA o sink */
            data_sink_load(&sample);
        }
    }
}
