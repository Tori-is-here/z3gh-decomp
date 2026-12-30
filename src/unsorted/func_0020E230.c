#include "m2c_prelude.h"
extern void update_motion_parameter_sets(u8 *, s32);
extern s8 D_00428074;
extern u8 *D_00428160;

s32 func_0020E230(u8 *arg0, s32 arg1)
{
    f32 limit = *((f32 *)(arg0 + 0x20F8)) - 1.0f;
    f32 rate;
    s32 paused;
    u8 *motion;
    s32 value;
    u8 *track;
    s32 i;
    s32 offset;
    if (D_00428160) {
        paused = *((s32 *)(D_00428160 + 0x892C));
    } else {
        paused = 0;
    }
    if (paused) {
        return 0;
    }
    if (!(*((u8 **)(arg0 + 0x9C)))) {
        return 0;
    }
    if (*((s32 *)(arg0 + 0x20EC)) & 0x10) {
        *((f32 *)(arg0 + 0x20F0)) += *((f32 *)(arg0 + 0x20FC));
    } else {
        if (D_00428160) {
            rate = *((f32 *)(D_00428160 + 0x8930));
        } else {
            rate = (D_00428074 != 3) ? (1.0f) : (1.2f);
        }
        *((f32 *)(arg0 + 0x20F0)) += *((f32 *)(arg0 + 0x20FC)) * rate;
    }
    if (*((f32 *)(arg0 + 0x20F0)) < 0.0f) {
        *((f32 *)(arg0 + 0x20F0)) = 0.0f;
    }
    if (!(*((f32 *)(arg0 + 0x20F0)) <= limit)) {
        if (arg1) {
            *((f32 *)(arg0 + 0x20F0)) -= limit;
        } else {
            *((f32 *)(arg0 + 0x20F0)) = limit;
        }
        arg1 = 1;
    } else {
        arg1 = 0;
    }
    value = *((s32 *)(arg0 + 0x2100));
    motion = *((u8 **)(arg0 + 0x9C));
    track = motion + 0x41C;
    if (*((s32 *)track) != value) {
        for (i = 0; i < *((s32 *)(motion + 0x418)); i++) {
            offset = i * 0x40;
            *((s32 *)(*((u8 **)(track + 0x10)) + offset + 0x30)) = -1;
            *((s32 *)(*((u8 **)(track + 0x10)) + offset + 0x34)) = -1;
            *((s32 *)(*((u8 **)(track + 0x10)) + offset + 0x38)) = -1;
        }

        *((f32 *)(track + 0xC)) = -1.0f;
    }
    *((s32 *)track) = value;
    *((f32 *)(*((u8 **)(arg0 + 0x9C)) + 0x424)) = *((f32 *)(arg0 + 0x20F0));
    update_motion_parameter_sets(*((u8 **)(arg0 + 0x9C)), 0);
    return arg1;
}
