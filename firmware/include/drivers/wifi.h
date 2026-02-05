#ifndef WIFI_H
#define WIFI_H

#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "lwip/ip_addr.h"

int wifi_init();
int wifi_connect();
void wifi_poll();
void wifi_deinit();

#endif