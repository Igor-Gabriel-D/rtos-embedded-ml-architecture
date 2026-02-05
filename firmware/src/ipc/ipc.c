#include "ipc/ipc.h"

#define IPC_SAMPLE_QUEUE_LEN  8

static QueueHandle_t sample_queue = NULL;

void ipc_init(void)
{
    sample_queue = xQueueCreate(
        IPC_SAMPLE_QUEUE_LEN,
        sizeof(imu_sample_t)
    );

    configASSERT(sample_queue != NULL);
}

BaseType_t ipc_send_sample(const imu_sample_t *sample)
{
    return xQueueSend(sample_queue, sample, 0);
}

BaseType_t ipc_receive_sample(imu_sample_t *sample, TickType_t timeout)
{
    return xQueueReceive(sample_queue, sample, timeout);
}
