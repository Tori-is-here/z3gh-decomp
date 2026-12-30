#include "m2c_prelude.h"

extern s32 D_00427A5C;
extern s32 g_render_data_base;

s32 func_0024B2F0(s32 arg0, s32 arg1)
{
    s32 var_a1;
    u8 *temp_a2;
    var_a1 = arg1;
    temp_a2 = (unsigned char *)(g_render_data_base + arg0 * 0x2030 + 0x830);
    if (var_a1 < 0) {
        if (*((s32 *)(((s8 *)temp_a2) + 0x1CFC)) == 0x23) {
            if (*((s32 *)(((s8 *)temp_a2) + 0xBA4)) != 0) {
                var_a1 = 1;
            } else {
                var_a1 = 0;
            }
        } else {
            var_a1 = 0;
        }
    }
    return D_00427A5C + arg0 * 0x480 + var_a1 * 0x220 + 0x50;
}
