#include "character_animation_state.h"

#include <stdint.h>

extern void func_001EA470(int32_t mode, int32_t command,
                         uint32_t selection_mask, void *output_record,
                         float offset, float scale);

/* Target 0x001E3C90. Start command 0x52 only when no request is pending. */
void begin_character_animation_command_52_if_idle(void *character_state)
{
    if (*((const int32_t *)(((uint8_t *)character_state) + 0x1a94u)) <= 0) {
        func_001EA470(1, 0x52, 0, ((uint8_t *)character_state) + 0x1a90u, 0.0f, 1.0f);
    }
}
