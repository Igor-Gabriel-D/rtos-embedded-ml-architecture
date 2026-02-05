#include "core0/core0_tasks.h"

#include "FreeRTOS.h"
#include "task.h"

#include "pipeline/acquisition.h"
#include "pipeline/transmission.h"
#include "services/wifi_service.h"

#include "data/types.h"
#include "queue.h"   // <<< FALTOU ISSO

/* Tamanhos de stack */
#define STACK_ACQUISITION 1024

/* Prioridades */
#define PRIO_ACQUISITION  3

void core0_tasks_start(void) {

    QueueHandle_t pipeline_queue;

    pipeline_queue = xQueueCreate(4, sizeof(imu_sample_t));

    xTaskCreate(
        acquisition_task,
        "acquisition",
        STACK_ACQUISITION,
        pipeline_queue,
        PRIO_ACQUISITION,
        NULL
    );

    xTaskCreate(
        transmission_task,
        "transmission",
        1024,      // stack size
        pipeline_queue,
        2,         // prioridade média
        NULL
    );

    
    xTaskCreate(
        wifi_task,
        "WiFi",
        1024,      // stack size
        NULL,      // parâmetro
        2,         // prioridade média
        NULL
    );
    


}
