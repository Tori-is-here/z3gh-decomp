#include "character_animation_state.h"
#include "render_data_context.h"
#include "vu_matrix_state.h"
#include <stdint.h>
#include "vu_inline.h"

typedef union ClipVector { __int128 quad; float v[4]; } ClipVector;

void update_character_view_projection_coordinates(void *character_state)
{
    uint8_t *state = character_state;
    ClipVector transformed;
    ClipVector input;
    float depth;
    vu_copy(&input, (void *)(state + 0x650));
    if (*((int8_t *)(state + 0x1ff9))) {
        input.v[1] = *((float *)(state + 0x64));
    } else {
        input.v[1] = *((float *)(state + 0x44));
    }
    save_vu_matrix_and_load_optional(((uint8_t *)g_render_data_base) + 0x60);
    {
        void *d_ = &transformed;
        void *s_ = &input;
        vu_transform_point(d_, s_);
    }
    vu_restore_transform();
    *((float *)(state + 0x1390)) = transformed.v[0];
    *((float *)(state + 0x1394)) = transformed.v[1];
    depth = transformed.v[2];
    if (depth < 0.0f) {
        *((float *)(state + 0x1390)) /= -depth;
        *((float *)(state + 0x1394)) /= transformed.v[2];
    }
}
