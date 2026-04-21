#ifndef MODEL_RUNTIME_H
#define MODEL_RUNTIME_H

#include "models/har/model.h"

float model_predict(float x);
void standardize(float x[7][1]);
#endif
