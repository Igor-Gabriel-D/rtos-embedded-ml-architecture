// include/core0/data_source.h
#ifndef DATA_SINK_H
#define DATA_SINK_H

#include "types.h"

int data_sink_init(void);
int data_sink_load(imu_sample_t *sample);
void data_sink_deinit(void);


#endif
