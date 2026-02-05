
#include "hardware/i2c.h"
#include "pico/cyw43_arch.h"
#include "lwip/apps/mqtt.h"
#include "lwip/ip_addr.h"
#include "pico/multicore.h"

#include "FreeRTOS.h"
#include "task.h"

#include "drivers/mpu6050.h"
#include "core0/core0_tasks.h"
#include "ipc/ipc.h"

/*
tasks/
    acquisition/
    processing/
    inference/
    load/
*/



int main() {
    stdio_init_all();

    sleep_ms(2000); 
    printf("BOOT OK\n");

    i2c_init(I2C_PORT, 100 * 1000);
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);

    //ipc_init();   




    core0_tasks_start();
    vTaskStartScheduler();
    //vTaskStartScheduler();

    /* Nunca deve chegar aqui */
    while (1) {
        tight_loop_contents();
    }
}
