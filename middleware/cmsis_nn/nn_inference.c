#include "nn_inference.h"

#include <arm_nnfunctions.h>

/*
 * Quantized int8 weights exported from training.
 * Dequantized value: real_weight = int8_value * (input_scale * weight_scale / output_scale)
 * CMSIS-NN applies per-channel multiplier/shift instead of float scales at runtime.
 */
static const int8_t s_filter_data[8] = {-72, 32, -107, -50, 81, -114, -7, -127};

/*
 * int32 bias values include the bias-left-shift applied during TFLite export.
 * Bias is accumulated in widened int32 before requantization to int8 output.
 */
static const int32_t s_bias_data[1] = {6388};

/*
 * Per-channel requantization parameters.
 * These map to Arm DSP SMLAD / SSAT fast paths inside CMSIS-NN kernels on Cortex-M4.
 */
static const int32_t s_output_mult[1] = {1625013239};
static const int32_t s_output_shift[1] = {-8};

static int8_t s_workspace[512];
static int initialized;

void nn_inference_init(void)
{
    initialized = 1;
}

int32_t nn_inference_conv2d_s8_demo(const int8_t *input_frame, int8_t *output, uint32_t output_len)
{
    if ((input_frame == 0) || (output == 0) || (output_len < 20U) || !initialized) {
        return -1;
    }

    cmsis_nn_context ctx;
    cmsis_nn_conv_params conv_params;
    cmsis_nn_per_channel_quant_params quant_params;
    cmsis_nn_dims input_dims;
    cmsis_nn_dims filter_dims;
    cmsis_nn_dims bias_dims;
    cmsis_nn_dims output_dims;

    input_dims.n = 1;
    input_dims.w = 5;
    input_dims.h = 8;
    input_dims.c = 1;
    filter_dims.w = 2;
    filter_dims.h = 4;
    filter_dims.c = 1;
    bias_dims.c = 1;
    output_dims.w = 4;
    output_dims.h = 5;
    output_dims.c = 1;

    conv_params.padding.w = 0;
    conv_params.padding.h = 0;
    conv_params.stride.w = 1;
    conv_params.stride.h = 1;
    conv_params.dilation.w = 1;
    conv_params.dilation.h = 1;
    conv_params.input_offset = 128;
    conv_params.output_offset = 127;
    conv_params.activation.min = -128;
    conv_params.activation.max = 127;

    quant_params.multiplier = (int32_t *)s_output_mult;
    quant_params.shift = (int32_t *)s_output_shift;

    const int32_t buf_size = arm_convolve_wrapper_s8_get_buffer_size(
        &conv_params, &input_dims, &filter_dims, &output_dims);

    if ((buf_size < 0) || ((uint32_t)buf_size > sizeof(s_workspace))) {
        return -1;
    }

    ctx.buf = s_workspace;
    ctx.size = (uint32_t)buf_size;

    const arm_cmsis_nn_status status = arm_convolve_wrapper_s8(&ctx,
                                                               &conv_params,
                                                               &quant_params,
                                                               &input_dims,
                                                               input_frame,
                                                               &filter_dims,
                                                               s_filter_data,
                                                               &bias_dims,
                                                               s_bias_data,
                                                               &output_dims,
                                                               output);

    if (status != ARM_CMSIS_NN_SUCCESS) {
        return -1;
    }

    int32_t checksum = 0;
    for (uint32_t i = 0U; i < 20U; i++) {
        checksum += output[i];
    }

    return checksum;
}
