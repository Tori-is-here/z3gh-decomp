#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Color {
    u8 r, g, b, a;
} Color;

typedef struct ColorRecord {
    f32 scale[4];
    Color offset;
} ColorRecord;

typedef struct RenderState {
    f32 position[4];
    f32 scale[4];
    Color offset;
} RenderState;

extern s32 *D_004282C4;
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

static inline void copy_color(Color *dst, Color *src)
{
    dst->r = src->r;
    dst->g = src->g;
    dst->b = src->b;
    dst->a = src->a;
}

void apply_render_color_record(ColorRecord *record)
{
    s32 flags = *D_004282C4;

    if (flags & 2)
        return;
    if (flags & 0x80) {
        vu_copy(D_004282C0->scale, record->scale);
        copy_color(&D_004282C0->offset, &record->offset);
    } else {
        vu_scale(D_004282C0->scale, D_004282C0->scale, record->scale);
        add_color(&D_004282C0->offset, D_004282C0->offset, record->offset);
    }
}
