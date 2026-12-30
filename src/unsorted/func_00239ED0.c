#include "m2c_prelude.h"

M2C_UNK memset_00125858();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
extern u8 *g_render_data_base;
extern M2C_UNK D_00541920[];

void func_00239ED0(void)
{
    s32 var_s0;
    s8 *var_s1;
    s32 temp_a0;
    s8 *new_var;
    var_s0 = 0;
    if (0 < *((s32 *)(((s8 *)g_render_data_base) + 0x8918))) {
        var_s1 = &(*D_00541920);
        do {
            new_var = (s8 *)var_s1;
            if (*((s32 *)(new_var + 4)) != 0) {
                release_file_work_reference(*((s32 *)(new_var + 0)));
                *((s32 *)(new_var + 0)) = 0;
                *((s32 *)(new_var + 4)) = 0;
            } else {
                temp_a0 = *((s32 *)(new_var + 0));
                if (temp_a0 != 0) {
                    release_file_request(temp_a0, 0);
                    *((s32 *)(new_var + 0)) = 0;
                }
            }
            var_s0 += 1;
            var_s1 += 0xC0;
        } while (var_s0 < *((s32 *)(((s8 *)g_render_data_base) + 0x8918)));
    }
    memset_00125858(&(*D_00541920), 0, 0x300);
}
