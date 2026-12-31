#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Color {
    u8 r, g, b, a;
} Color;

typedef struct RenderState {
    f32 x, y;
    u8 unknown_08[8];
    f32 color[4];
    Color offset;
    u8 unknown_24[0xC];
    f32 scale[4];
    f32 unknown_40;
} RenderState;

extern RenderState *D_004282C0;

static inline void vu_scale(void *dst, void *a, void *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vmul.xyzw vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline u8 add_saturated(u8 a, u8 b)
{
    s32 sum = a + b;

    return sum > 255 ? 255 : sum;
}

static inline void add_color(Color *dst, Color old, Color added)
{
    u8 r = add_saturated(old.r, added.r);
    u8 g = add_saturated(old.g, added.g);
    u8 b = add_saturated(old.b, added.b);
    u8 a = add_saturated(old.a, added.a);

    dst->r = r;
    dst->g = g;
    dst->b = b;
    dst->a = a;
}

void update_render_state_record(RenderState *state)
{
    RenderState *current = D_004282C0;

    vu_scale(current->color, current->color, state->color);
    add_color(&current->offset, current->offset, state->offset);
    current->x += current->scale[0] * state->x;
    current->y += current->scale[1] * state->y;
    current->scale[0] *= state->scale[0];
    current->scale[1] *= state->scale[1];
    current->scale[2] *= state->scale[2];
    current->scale[3] *= state->scale[3];
    current->unknown_40 += state->unknown_40;
}
