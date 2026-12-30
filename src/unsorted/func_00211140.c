#include "m2c_prelude.h"

extern void update_mapped_short_track_values(void *, s32, f32);
extern s8 D_00428074;
extern u8 *g_render_data_base;
extern u8 D_0051E750[];

s32 func_00211140(s32 arg0, s32 arg1)
{
    u8 *p = D_0051E750 + arg0 * 0x2140;
    f32 limit = *(f32 *)(p + 0x210C) - 1.0f;
    f32 rate;
    s32 paused;
    if (g_render_data_base) {
        paused = *(s32 *)(g_render_data_base + 0x892C);
    } else {
        paused = 0;
    }
    if (paused) return 0;
    if (*(s32 *)(p + 0x20EC) & 0x10) {
        *(f32 *)(p + 0x2104) += *(f32 *)(p + 0x2110);
    } else {
        if (g_render_data_base) {
            rate = *(f32 *)(g_render_data_base + 0x8930);
        } else {
            rate = D_00428074 != 3 ? 1.0f : 1.2f;
        }
        *(f32 *)(p + 0x2104) += *(f32 *)(p + 0x2110) * rate;
    }
    if (*(f32 *)(p + 0x2104) < 0.0f) {
        *(f32 *)(p + 0x2104) = 0.0f;
    }
    if (!(*(f32 *)(p + 0x2104) <= limit)) {
        if (arg1) {
            *(f32 *)(p + 0x2104) -= limit;
        } else {
            *(f32 *)(p + 0x2104) = limit;
        }
        arg1 = 1;
    } else {
        arg1 = 0;
    }
    update_mapped_short_track_values(p + 0xA0, *(s32 *)(p + 0x2114), *(f32 *)(p + 0x2104));
    return arg1;
}
