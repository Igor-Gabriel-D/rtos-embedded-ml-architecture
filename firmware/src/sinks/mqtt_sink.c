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
static volatile bool publish_busy = false;

/* ---------- MQTT callbacks ---------- */

static void mqtt_pub_cb(void *arg, err_t err) {
    publish_busy = false;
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
    if (!mqtt_connected) return -1;
    if (publish_busy) return 0;

    char msg[96];
    snprintf(msg, sizeof(msg),
             "AX=%.3f AY=%.3f AZ=%.3f",
             sample->ax, sample->ay, sample->az);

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
