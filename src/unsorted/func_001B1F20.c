#include "m2c_prelude.h"

extern void set_render_animation_time_scale(f32);
extern void thunk_FUN_002361f0_001EA290(void);
extern void (*D_0041F980[])(void);
extern u8 *g_render_data_base;
extern f32 D_004D3468[], D_004D346C[];
#define F32(p,o) (*(f32 *)((p)+(o)))
#define S32(p,o) (*(s32 *)((p)+(o)))
#define S16(p,o) (*(s16 *)((p)+(o)))
#define S8(p,o) (*(s8 *)((p)+(o)))
void func_001B1F20(void)
{
    u8 *base = g_render_data_base;
    s32 i;            /* controller ordinal */
    u8 *p;            /* current controller block */
    s32 count;        /* run-time controller count */
    f32 value, next;
    s8 state;
    if (S32(base,0x892C) == 0) {
        F32(base,0x8954) += F32(base,0x8930);
        if (!S8(base,0x8AF2)) F32(base,0x8958) += F32(base,0x8930);
    }
    D_0041F980[S32(base,0x8938)]();
    *D_004D3468 = F32(base,0x8934);
    *D_004D346C = F32(base,0x8934) / 60.0f;
    set_render_animation_time_scale(F32(base,0x8934));
    count = S32(base,0x8918);
    value = F32(base,0x20D4);
    i = 1;
    if (count > 1) {
        p = base + 0x2030;
        do {
            next = F32(p,0x20D4);
            value = value < next ? value : next;
            ++i;
            p += 0x2030;
        } while (i < count);
    }
    F32(base,0x8930) = value * F32(base,0x8934);
    S8(base,0x8AF0) = 0;
    if (S16(base,0x7E2) == 3) {
        state = S8(g_render_data_base,0x89B8);
        if (state != S8(base,0x8AF5)) {
            S8(base,0x8AF5) = state;
            thunk_FUN_002361f0_001EA290();
        }
    }
}
