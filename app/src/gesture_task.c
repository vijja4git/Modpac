#include "gesture_task.h"

#include "hal_debug.h"
#include "nn_inference.h"

#define GESTURE_INPUT_W 5U
#define GESTURE_INPUT_H 8U
#define GESTURE_INPUT_C 1U
#define GESTURE_INPUT_SIZE (GESTURE_INPUT_W * GESTURE_INPUT_H * GESTURE_INPUT_C)
#define GESTURE_OUTPUT_SIZE 20U

static int8_t s_input_frame[GESTURE_INPUT_SIZE];
static int8_t s_output_tensor[GESTURE_OUTPUT_SIZE];
static uint32_t s_run_count;

void gesture_task_run_once(void)
{
    for (uint32_t i = 0U; i < GESTURE_INPUT_SIZE; i++) {
        s_input_frame[i] = (int8_t)((i + s_run_count) & 0x7F);
    }

    const int32_t checksum = nn_inference_conv2d_s8_demo(
        s_input_frame, s_output_tensor, GESTURE_OUTPUT_SIZE);

    if (checksum >= 0) {
        debug_puts("[gesture] conv2d checksum=");
        debug_put_u32((uint32_t)checksum);
        debug_puts("\r\n");
    }

    s_run_count++;
}
