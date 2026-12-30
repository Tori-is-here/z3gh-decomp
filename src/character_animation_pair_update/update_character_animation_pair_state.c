#include "character_animation_state.h"
#include "character_motion_constraints.h"
#include "render_data_context.h"
#include <stdint.h>
#include "vu_inline.h"

void update_character_animation_pair_state(void *character_state)
{
    uint8_t *context = (uint8_t *)g_render_data_base;
    uint8_t *state = character_state;
    float step;
    update_character_animation_playback(state + 0x650);
    update_character_animation_playback(state + 0xcd0);
    step = *((float *)(state + 0xc9c)) * *((float *)(context + 0x8930));
    if (!(*((float *)(state + 0x180c)) <= 0.0f)) {
        *((float *)(state + 0x180c)) -= step;
    }
    if (*((float *)(state + 0x180c)) < 0.0f) {
        *((float *)(state + 0x180c)) = 0.0f;
    }
    if (*((int8_t *)(state + 0x1ff8)) == -1) {
        *((float *)(state + 0x18a0)) += *((float *)(context + 0x8930));
    } else {
        *((float *)(state + 0x18a0)) = 0.0f;
    }
    apply_masked_motion_matrix_offsets(state + 0x650, 0xffffffffu);
    vu_copy(state + 0x80, state + 0x650);
    *((float *)(state + 0x84)) += *(*((float **)(state + 0xb94)));
    vu_copy(state + 0x60, state + 0x650);
    if (!(*((int8_t *)(state + 0x1ff9)))) {
        *((float *)(state + 0x64)) = *((float *)(state + 0x44));
        return;
    }
    *((float *)(state + 0x64)) = *((float *)(state + 0x44)) + *(*((float **)(state + 0xb94)));
}
