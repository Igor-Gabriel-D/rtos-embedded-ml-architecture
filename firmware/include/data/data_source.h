// include/core0/data_source.h
#ifndef DATA_SOURCE_H
#define DATA_SOURCE_H

#include "types.h"

int data_source_init(void);
int data_source_read(ch1_sample_t *sample);
void data_source_deinit(void);



#endif
