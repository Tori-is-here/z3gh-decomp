#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern s32 D_00427A58;

void func_002467E0(s32 arg0)
{
    s8 *new_var;
    s32 temp_a0;
    u8 *temp_a0_2;
    int var_s0;
    s32 *var_s1;
    var_s1 = (s32 *)(D_00427A58 + arg0 * 0x1A4);
    new_var = (s8 *)var_s1;
    if (*((s32 *)(new_var + 4)) != 0) {
        release_file_work_reference(*((s32 *)new_var), arg0 * 0xF);
        *((s32 *)new_var) = 0;
        *((s32 *)(new_var + 4)) = 0;
    } else {
        temp_a0 = *((s32 *)new_var);
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
            *((s32 *)new_var) = 0;
        }
    }
    var_s0 = 0;
    do {
        temp_a0_2 = (u8 *)(*((s32 *)(new_var + 0xD4)));
        if (temp_a0_2 != 0) {
            release_pool_block(temp_a0_2);
        }
        var_s0 += 1;
        *((s32 *)(new_var + 0xD4)) = 0;
        new_var += 4;
    } while (var_s0 < 0x30);
}
