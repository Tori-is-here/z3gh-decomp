#include "m2c_prelude.h"
extern f32 D_004D27E4[];
void advance_effect_timeline_track(void *);
void advance_effect_render_track(void *);
void install_character_transform_resource_context(void *);
void func_001F8AE0(void *);
void func_002D6C00(u8 *arg0)
{
    u8 *base;
    u8 *entry;
    s32 group;
    u32 mask;
    u8 *p;
    f32 *x;
    f32 *y;
    s32 index;
    f32 dt;
    f32 value;
    u8 *track;
    entry = *((u8 **)(arg0 + 0x30));
    dt = *D_004D27E4;
    track = *((u8 **)(arg0 + 0x10));
    base = arg0 + 0x30;
    if (entry != 0) {
        group = *((s32 *)entry);
        mask = 0;
        do {
            index = *((s32 *)(entry + 4));
            if (!(mask >> index & 1)) {
                p = base + (index - 6) * 4;
                x = (f32 *)(p + 0x10);
                *x += *((f32 *)(entry + 8)) * dt;
                *((f32 *)(p + 0x20)) += *((f32 *)(entry + 0xC)) * dt;
                value = *x;
                y = (f32 *)(p + 0x20);
                if (!(value <= 1.0f)) {
                    *x = 0;
                } else {
                    if (value < 0.0f) {
                        *x = 1.0f;
                    }
                }
                value = *y;
                if (!(value <= 1.0f)) {
                    *y = 0.0f;
                } else {
                    if (value < 0.0f) {
                        *y = 1.0f;
                    }
                }
                mask |= 1 << *((s32 *)(entry + 4));
                if (mask == 0x3C00) {
                    break;
                }
            }
            entry += 0x10;
        } while (*((s32 *)entry) == group);
    }
    if (((s32)(*((u8 **)(track + 0xC)))) != 0)
        advance_effect_timeline_track(track);
    if (((s32)(*((u8 **)(track + 8)))) != 0) {
        advance_effect_render_track(track);
        install_character_transform_resource_context(*((void **)(*((u8 **)(track + 8)))));
    }
    {
        u8 *t = *((u8 **)(arg0 + 0x10));
        u8 *v = *((u8 **)(t + 0x10));
        if (v != 0) {
            if (*((f32 *)(*((u8 **)(t + 8)) + 4)) == 0.0f)
                *((f32 *)(v + 4)) = 0.0f;
            func_001F8AE0(*((u8 **)(arg0 + 0x10)));
        }
    }
}
