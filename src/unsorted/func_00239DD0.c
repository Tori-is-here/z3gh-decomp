#include "m2c_prelude.h"

s32 func_002343B0(u8 *arg0);
s32 advance_character_resource_action_script(u8 *arg0);
extern s32 g_render_data_base;
typedef struct { u8 pad[0x42]; s8 v; u8 pad2[0xC0 - 0x43]; } E;
extern E D_00541920[];

s32 func_00239DD0(u8 *arg0)
{
    s32 idx = *((s32 *)(g_render_data_base + ((s8)arg0[6]) * 0x2030 + 0x1B80));
    s8 *new_var;
    new_var = &D_00541920[idx].v;
    if (*new_var <= -1) {
        return func_002343B0(arg0);
    } else {
        return advance_character_resource_action_script(arg0);
    }
}
