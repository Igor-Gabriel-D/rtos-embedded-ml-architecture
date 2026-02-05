// mqtt_sink.c — WiFi + MQTT tudo no sink, simples e funcional

#include <stdio.h>
#include <string.h>

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

#include "lwip/apps/mqtt.h"
#include "lwip/ip_addr.h"

#include "data/data_sink.h"
#include "data/types.h"

#include "wifi_secrets.h"
#include "mqtt_secrets.h"

#include "services/global.h"

static mqtt_client_t *client = NULL;
static volatile bool mqtt_connected = false;

#define MAX_SAMPLES 1500

static float samples[MAX_SAMPLES][3];
static int sample_count = 0;
static int send_index = 0;

static bool publish_busy = false;


/* ---------- MQTT callbacks ---------- */

static void mqtt_pub_cb(void *arg, err_t err) {
    publish_busy = false;

    if (err == ERR_OK) {
        send_index++;   // avança SOMENTE quando publicou com sucesso
    }
}

static void mqtt_conn_cb(mqtt_client_t *c, void *arg,
                         mqtt_connection_status_t status) {
    if (status == MQTT_CONNECT_ACCEPTED) {
        mqtt_connected = true;
    } else {
        mqtt_connected = false;
    }
}



/* ---------- Sink API ---------- */

int data_sink_init(void) {
    /*
    if (cyw43_arch_init()) return -1;

    cyw43_arch_enable_sta_mode();
    if (cyw43_arch_wifi_connect_timeout_ms(
            WIFI_SSID,
            WIFI_PASSWORD,
            CYW43_AUTH_WPA2_AES_PSK,
            10000)) {
        return -1;
    }

    xTaskCreate(
        net_poll_task,
        "net_poll",
        512,
        NULL,
        tskIDLE_PRIORITY + 2,
        NULL
    );
    */
    while (!wifi_status){
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    


    client = mqtt_client_new();
    if (!client) return -1;

    struct mqtt_connect_client_info_t ci = {
        .client_id = "pico_w",
        .keep_alive = 60
    };

    ip_addr_t broker_ip;
    ipaddr_aton(MQTT_SERVER_IP, &broker_ip);

    if (mqtt_client_connect(
            client,
            &broker_ip,
            1883,
            mqtt_conn_cb,
            NULL,
            &ci) != ERR_OK) {
        return -1;
    }

    return 0;
}



int data_sink_load(imu_sample_t *sample) {
    if (!sample) return -1;

    /* =========================
       FASE 1 — COLETA
       ========================= */
    if (sample_count < MAX_SAMPLES) {
        samples[sample_count][0] = sample->ax;
        samples[sample_count][1] = sample->ay;
        samples[sample_count][2] = sample->az;
        sample_count++;
        printf("Amostra %d coletada\n", sample_count);
        return 0;   // ainda não publica
    }

    /* =========================
       FASE 2 — ENVIO
       ========================= */
    if (!mqtt_connected) return -1;
    if (publish_busy)    return 0;

    if (send_index >= MAX_SAMPLES) {
        return 0;   // tudo já foi enviado
    }

    char msg[96];
    snprintf(msg, sizeof(msg),
             "AX=%.3f AY=%.3f AZ=%.3f",
             samples[send_index][0],
             samples[send_index][1],
             samples[send_index][2]);

    publish_busy = true;

    err_t err = mqtt_publish(
        client,
        MQTT_TOPIC,
        msg,
        strlen(msg),
        0,
        0,
        mqtt_pub_cb,
        NULL
    );

    if (err != ERR_OK) {
        publish_busy = false;
        return -1;
    }

    return 0;
}


void data_sink_deinit(void) {
    if (client) {
        mqtt_disconnect(client);
        client = NULL;
    }
    cyw43_arch_deinit();
}
