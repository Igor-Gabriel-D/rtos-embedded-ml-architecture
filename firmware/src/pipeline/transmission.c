#include "FreeRTOS.h"

#include "task.h"
#include "pipeline/transmission.h"

#include "data/data_sink.h"

#include "queue.h"   // <<< FALTOU ISSO

#include "stdio.h"
#include "pico/stdlib.h"

void transmission_task(void *param) {
    QueueHandle_t in_queue = (QueueHandle_t)param;
    ch1_sample_t mpu_sample;
    ch2_sample_t sin_sample;

    data_sink_init();

    for (;;) {
        /* BLOQUEIA até alguém enviar dado */
        //printf("debug ok\n");
        if (xQueueReceive(in_queue, &sin_sample, portMAX_DELAY)) {

            /* CHAMA o sink */
            data_sink_load(&sin_sample);
        }
    }
}
