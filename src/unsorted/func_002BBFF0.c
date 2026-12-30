#include "m2c_prelude.h"

M2C_UNK dispatch_registered_resource_format();
s32 get_scene_runtime_mode();
M2C_UNK retire_tcb_record();
extern void *g_mode_reset_word_004284C8;

void func_002BBFF0(s32 arg0)
{
    int new_var;
    if (get_scene_runtime_mode() == 0) {
        return;
    }
    if (*((s16 *)(((s8 *)(*((void **)(((s8 *)g_mode_reset_word_004284C8) + 4)))) + 4)) != 3) {
        return;
    }
    *((s32 *)(((s8 *)g_mode_reset_word_004284C8) + 0x2C)) = 1;
    dispatch_registered_resource_format(
        *((s32 *)(((s8 *)(*((void **)(((s8 *)g_mode_reset_word_004284C8) + (new_var = 0))))) + 0x54)));
    *((s32 *)(((s8 *)g_mode_reset_word_004284C8) + 0x10)) = *((s32 *)(((s8 *)(*((void **)g_mode_reset_word_004284C8))) + 0x54));
    dispatch_registered_resource_format(*((s32 *)(((s8 *)(*((void **)(((s8 *)g_mode_reset_word_004284C8) + 4)))) + 0x54)));
    *((s32 *)(((s8 *)g_mode_reset_word_004284C8) + 0x14)) = *((s32 *)(((s8 *)(*((void **)(((s8 *)g_mode_reset_word_004284C8) + 4)))) + 0x54));
    retire_tcb_record(arg0);
}
