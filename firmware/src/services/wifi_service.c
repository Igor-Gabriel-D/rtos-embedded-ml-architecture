#include "drivers/wifi.h"
#include "services/wifi_service.h"
#include <stdio.h>
#include "services/global.h"


bool wifi_status = false;

#define WIFI_TASK_PERIOD_MS 10  // tempo entre polls

void wifi_task(void *param) {

    if (wifi_init() != 0) {
        printf("[WIFI] Erro na inicializacao!\n");
        vTaskDelete(NULL);
        return;
    }

    
    if (wifi_connect() != 0) {
        printf("[WIFI] Erro ao conectar!\n");
        vTaskDelete(NULL);
        return;
    }

    printf("[WIFI] Conectado na rede!\n");
    wifi_status = true;

    while (1) {
        wifi_poll();  

        vTaskDelay(pdMS_TO_TICKS(WIFI_TASK_PERIOD_MS));
    }

    
    wifi_deinit();
    vTaskDelete(NULL);
}

