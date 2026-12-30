#include "m2c_prelude.h"

s32 func_00239B90(void *);
s32 lookup_animation_hyper_mode_mask(void);
extern void *g_render_data_base;

s32 func_001E9C80(void *arg0)
{
    s32 flags;
    s32 result;
    if (*(s8 *)((s8 *)arg0 + 0x1FF8) < 2)
        return 0;
    if (g_render_data_base != 0)
        flags = *(s32 *)((s8 *)g_render_data_base + 0x8AE8) & 0x1000;
    else
        flags = 0;
    if (flags != 0)
        return 0;
    switch (*(s16 *)((s8 *)g_render_data_base + 0x7E2)) {
    case 3:
        if (*(s8 *)((s8 *)g_render_data_base + 0x89B7) != 3) {
            return *(s8 *)((s8 *)g_render_data_base + 0x89BB) == 1 ? 0x23 : -1;
        }
        break;
    case 4:
        if (lookup_animation_hyper_mode_mask() & 0x10000)
            return 0x23;
        break;
    }
    result = func_00239B90(arg0);
    if (result == 0x24 || result == 0x25) {
        if (g_render_data_base != 0)
            flags = *(s32 *)((s8 *)g_render_data_base + 0x8AE8) & 0x2000;
        else
            flags = 0;
        if (flags != 0)
            result = 0x23;
    }
    return result;
}
