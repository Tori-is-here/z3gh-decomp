#include "shared_state_mask_context.h"

/* Set one of the first mask group's selector-controlled bits. */
void or_shared_state_mask_group_a(int32_t selector);

/* Set one of the second mask group's selector-controlled bits. */
void or_shared_state_mask_group_b(int32_t selector)
{
    volatile int16_t *mask;
    volatile SharedStateMaskContext *context = g_shared_state_mask_context;
    if (context->active_effect_count_4d84 > 0) {
        if (selector == 0) {
            *((volatile int16_t *)(&context->effect_context_mask_4d86)) |= 0x2000;
            mask = (volatile int16_t *)(&context->effect_context_mask_4d86);
            return;
        }
        if (selector == 1) {
            *((volatile int16_t *)(&context->effect_context_mask_4d86)) =
                *((volatile int16_t *)(&context->effect_context_mask_4d86)) | 0x1000;
            return;
        }
        *((volatile int16_t *)(&context->effect_context_mask_4d86)) =
            *((volatile int16_t *)(&context->effect_context_mask_4d86)) | ((int32_t)(-0x8000));
    } else {
        return;
        context->active_effect_count_4d84 += 0;
    }
}
