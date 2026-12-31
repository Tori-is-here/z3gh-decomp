#include "m2c_prelude.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 color[4];
    s32 kind;
    f32 position_ease;
    f32 color_ease;
} KeyFrame;

static inline f32 ease(f32 time, f32 amount)
{
    return time * amount + (1.0f - amount) * (time * time);
}

static inline void vu_interpolate(void *out, void *from, void *to, f32 ratio)
{
    s32 bits;

    asm volatile {
        lqc2 vf1, 0(from)
        lqc2 vf2, 0(to)
        mfc1 bits, ratio
        qmtc2 bits, vf3
        vsub.xyzw vf2, vf2, vf1
        vaddax.xyzw ACC, vf1, vf0x
        vmaddx.xyzw vf2, vf2, vf3x
        sqc2 vf2, 0(out)
    }
}

static inline u8 blend_color(u8 from, u8 to, f32 ratio)
{
    f32 value = (1.0f - ratio) * from + ratio * to;

    return value >= 255.0f ? 255 : (u8)value;
}

void func_0022BCA0(KeyFrame *out, KeyFrame *from, KeyFrame *to, f32 time)
{
    f32 ratio;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;

    vu_interpolate(out, from, to, ease(time, from->position_ease));
    ratio = ease(time, from->color_ease);
    red = blend_color(from->color[0], to->color[0], ratio);
    green = blend_color(from->color[1], to->color[1], ratio);
    blue = blend_color(from->color[2], to->color[2], ratio);
    alpha = blend_color(from->color[3], to->color[3], ratio);
    out->color[0] = red;
    out->color[1] = green;
    out->color[2] = blue;
    out->color[3] = alpha;
    out->kind = from->kind;
}
