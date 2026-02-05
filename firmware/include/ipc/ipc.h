#ifndef IPC_H
#define IPC_H

#include <stdint.h>
#include "FreeRTOS.h"
#include "queue.h"
#include "data/types.h"



/* ===== API ===== */

/* inicializa o IPC */
void ipc_init(void);

/* envia uma amostra (Core 0 → Core 1 ou pipeline) */
BaseType_t ipc_send_sample(const imu_sample_t *sample);

/* recebe uma amostra */
BaseType_t ipc_receive_sample(imu_sample_t *sample, TickType_t timeout);

#endif
