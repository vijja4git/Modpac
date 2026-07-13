#pragma once

#include <stdint.h>

void nn_inference_init(void);
int32_t nn_inference_conv2d_s8_demo(const int8_t *input_frame, int8_t *output, uint32_t output_len);
