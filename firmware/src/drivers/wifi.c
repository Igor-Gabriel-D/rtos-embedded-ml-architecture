#include "drivers/wifi.h"
#include "wifi_secrets.h"


int wifi_init() {
    if (cyw43_arch_init()) {
        return -1;
    }
    return 0;
}

int wifi_connect() {
 
    cyw43_arch_enable_sta_mode();
    if (cyw43_arch_wifi_connect_timeout_ms(WIFI_SSID, WIFI_PASSWORD, CYW43_AUTH_WPA2_AES_PSK, 10000)) {
        return -1;
    }
    return 0;
}

void wifi_poll() {
    cyw43_arch_poll();
}

void wifi_deinit() {
    cyw43_arch_deinit();
}

