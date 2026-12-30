#include "m2c_prelude.h"

s32 queue_file_read_by_id();
extern s32 D_00427984;
extern s32 g_render_data_base;

s32 func_001B16E0(void)
{
    s32 *new_var;
    s32 var_v0;
    u8 *temp_s0;
    temp_s0 = (unsigned char *)(g_render_data_base + 0x810);
    new_var = &D_00427984;
    var_v0 = 0;
    if (*new_var != -1) {
        var_v0 = queue_file_read_by_id(*new_var, 0, 1);
        *((s32 *)(((s8 *)temp_s0) + 0x1C)) = var_v0;
    }
    return var_v0;
}
