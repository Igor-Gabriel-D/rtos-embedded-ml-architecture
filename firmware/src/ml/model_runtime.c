#include <stdio.h>
#include "ml/model_runtime.h"
#include <time.h>
#include <string.h>

#include "pico/float.h" // Funções de ponto flutuante aceleradas

/*
static inline float relu(float x) {
    return x > 0 ? x : 0;
}

void dense(
    int in_size,
    int out_size,
    const float W[in_size][out_size],
    const float B[out_size],
    const float in[in_size],
    float out[out_size],
    int relu_enable
) {
    for (int j = 0; j < out_size; j++) {
        float acc = B[j];
        for (int i = 0; i < in_size; i++) {
            acc += in[i] * W[i][j];
        }
        out[j] = relu_enable ? relu(acc) : acc;
    }
}
*/
// =========================
// =========================

float compute_magnitude(float ax, float ay, float az) {
    return sqrtf(ax*ax + ay*ay + az*az);
}

void compute_magnitude_sequence(float mag[7],
                                float ax[7],
                                float ay[7],
                                float az[7]) {

    for (int i = 0; i < 7; i++) {
        mag[i] = sqrtf(
            ax[i]*ax[i] +
            ay[i]*ay[i] +
            az[i]*az[i]
        );
    }
}

float sigmoid(float x) {
    return 1.0f / (1.0f + expf(-x));
}

float tanh_f(float x) {
    return tanhf(x);
}

// =========================
// MATRIZ x VETOR
// =========================
void matvec(float *out, const float *vec, const float *mat,
            int rows, int cols) {

    for (int j = 0; j < cols; j++) {
        out[j] = 0.0f;
        for (int i = 0; i < rows; i++) {
            out[j] += vec[i] * mat[i * cols + j];
        }
    }
}

// =========================
// LSTM STEP
// =========================
void lstm_step(
    float *x,
    float *h,
    float *c,
    const float *W,
    const float *R,
    const float *B
) {
    float gates[4 * LSTM_UNITS];
    float tmp[4 * LSTM_UNITS];

    matvec(gates, x, W, INPUT_SIZE, 4 * LSTM_UNITS);
    matvec(tmp, h, R, LSTM_UNITS, 4 * LSTM_UNITS);

    for (int i = 0; i < 4 * LSTM_UNITS; i++) {
        gates[i] += tmp[i] + B[i];
    }

    for (int i = 0; i < LSTM_UNITS; i++) {
        float i_gate = sigmoid(gates[i]);
        float f_gate = sigmoid(gates[i + LSTM_UNITS]);
        float c_gate = tanh_f(gates[i + 2 * LSTM_UNITS]);
        float o_gate = sigmoid(gates[i + 3 * LSTM_UNITS]);

        c[i] = f_gate * c[i] + i_gate * c_gate;
        h[i] = o_gate * tanh_f(c[i]);
    }
}

// =========================
// LSTM FORWARD
// =========================
void lstm_forward(
    float input[TIMESTEPS][INPUT_SIZE],
    float *output,
    const float *W,
    const float *R,
    const float *B
) {
    float h[LSTM_UNITS] = {0};
    float c[LSTM_UNITS] = {0};

    for (int t = 0; t < TIMESTEPS; t++) {
        lstm_step(input[t], h, c, W, R, B);
    }

    memcpy(output, h, sizeof(float) * LSTM_UNITS);
}

// =========================
// DENSE
// =========================
void dense(float *out, float *in,
           const float *W, const float *B,
           int in_size, int out_size) {

    for (int j = 0; j < out_size; j++) {
        out[j] = B[j];
        for (int i = 0; i < in_size; i++) {
            out[j] += in[i] * W[i * out_size + j];
        }
    }
}

// =========================
// RELU
// =========================
void relu(float *x, int size) {
    for (int i = 0; i < size; i++) {
        if (x[i] < 0) x[i] = 0;
    }
}

// =========================
// SOFTMAX
// =========================
void softmax(float *x, int size) {
    float max = x[0];
    for (int i = 1; i < size; i++) {
        if (x[i] > max) max = x[i];
    }

    float sum = 0.0f;
    for (int i = 0; i < size; i++) {
        x[i] = expf(x[i] - max);
        sum += x[i];
    }

    for (int i = 0; i < size; i++) {
        x[i] /= sum;
    }
}
static const float mean[] = {
    0.17099309f, 0.21509767f, 0.35097295f,
    0.43420749f, 0.47630119f, 0.43177398f,
    0.28742223f
};

static const float scale[] = {
    0.11184226f, 0.17691402f, 0.36715530f,
    0.44838136f, 0.43764905f, 0.39753380f,
    0.28300021f
};

void standardize(float x[7][1]) {
    for (int i = 0; i < 7; i++) {
        x[i][0] = (x[i][0] - mean[i]) / scale[i];
    }
}
// =========================
// PREDICT
// =========================
void predict(float input[TIMESTEPS][INPUT_SIZE], float *output) {

    float lstm_out[LSTM_UNITS];
    float dense1[DENSE1_UNITS];

    // LSTM
    lstm_forward(input, lstm_out, W_lstm, R_lstm, B_lstm);

    // Dense 1
    dense(dense1, lstm_out, W1, B1, LSTM_UNITS, DENSE1_UNITS);
    relu(dense1, DENSE1_UNITS);

    // Output
    dense(output, dense1, W2, B2, DENSE1_UNITS, NUM_CLASSES);
    softmax(output, NUM_CLASSES);
}

/*
float model_predict(float x) {
    float l0_in[1] = { x };
    float l0_out[L0_OUT];

    float l1_out[L1_OUT];
    float l2_out[L2_OUT];

    dense(L0_IN, L0_OUT, W0, B0, l0_in, l0_out, 1);
    dense(L1_IN, L1_OUT, W1, B1, l0_out, l1_out, 1);
    dense(L2_IN, L2_OUT, W2, B2, l1_out, l2_out, 0);

    return l2_out[0];
}
*/