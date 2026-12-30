#include "m2c_prelude.h"

typedef struct RenderState { f32 position[3]; u8 unknown_0C[0x24]; f32 scale[2]; u8 unknown_38[8]; f32 angle; } RenderState;
extern u32 *D_004282C4;
extern RenderState *D_004282C0;
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);
#include "vu_inline.h"
void apply_render_position_vector(f32 *offset)
{
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;

    if (*D_004282C4 & 1)
        return;
    if (*D_004282C4 & 0x40) {
        vu_copy(D_004282C0, offset);
        return;
    }
    lookup_phase_sine_cosine((s16)(32768.0f * D_004282C0->angle / 180.0f), &sine, &cosine);
    y = offset[0] * sine + offset[1] * cosine;
    x = offset[0] * cosine - offset[1] * sine;
    D_004282C0->position[0] += D_004282C0->scale[0] * x;
    D_004282C0->position[1] += D_004282C0->scale[1] * y;
    D_004282C0->position[2] = offset[2];
}
