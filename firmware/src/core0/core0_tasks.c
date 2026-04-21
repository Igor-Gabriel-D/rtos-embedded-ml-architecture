#include "core0/core0_tasks.h"

#include "FreeRTOS.h"
#include "task.h"

#include "pipeline/acquisition.h"
#include "pipeline/inference.h"
#include "pipeline/transmission.h"
#include "pipeline/pipeline_task.h"


#include "services/wifi_service.h"

#include "data/types.h"
#include "queue.h"   // <<< FALTOU ISSO

/* Tamanhos de stack */
#define STACK_ACQUISITION 1024

/* Prioridades */
#define PRIO_ACQUISITION  3

void core0_tasks_start(void) {



    xTaskCreate(
        pipeline_task,
        "pipeline",
        STACK_ACQUISITION,
        NULL,
        PRIO_ACQUISITION,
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
