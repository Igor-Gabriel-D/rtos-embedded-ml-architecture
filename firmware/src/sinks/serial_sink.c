#include "FreeRTOS.h"
#include "task.h"

#include <stdio.h>
#include "pico/stdlib.h"

#include "data/data_sink.h"

int data_sink_init(void) { return 0; }

int data_sink_load(ch1_sample_t *sample) {
    if (!sample) return -1;
    printf("AX: %.3f AY: %.3f AZ: %.3f Pred: %d\n", sample->ax, sample->ay, sample->az, sample->pred);
    //printf("X: %.3f ", sample->x);
    return 0;
}

void data_sink_deinit(void) { }