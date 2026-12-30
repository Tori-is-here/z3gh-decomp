#include "m2c_prelude.h"

M2C_UNK func_00249080();
M2C_UNK func_0024D2B0();
M2C_UNK func_002575F0();
M2C_UNK func_00260870();
M2C_UNK func_002D27C0();
M2C_UNK memset_00125858();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern u8 *D_00427A5C;
extern M2C_UNK D_00542810[];

void func_0024B950(void)
{
    s32 temp_a0;
    s32 *new_var;
    u8 *temp_a0_2;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s0;
    if (*((s32 *)(D_00427A5C + 0x9A0)) != 0) {
        release_file_work_reference(*((s32 *)(D_00427A5C + 0x99C)));
        *((s32 *)(D_00427A5C + 0x99C)) = 0;
        *((s32 *)(D_00427A5C + 0x9A0)) = 0;
    } else {
        temp_a0 = *((s32 *)(D_00427A5C + 0x99C));
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
            new_var = (s32 *)(D_00427A5C + 0x99C);
            *new_var = 0;
        }
    }
    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_a0_2 = (u8 *)(*((s32 *)(D_00427A5C + var_s0 + 0x95C)));
        if (temp_a0_2 != 0) {
            release_pool_block(temp_a0_2);
        }
        var_s1 += 1;
        *((s32 *)(D_00427A5C + var_s0 + 0x95C)) = 0;
        var_s0 += 4;
    } while (var_s1 < 0x10);
    var_s0_2 = 0;
    do {
        func_00249080(var_s0_2, 0);
        func_00249080(var_s0_2, 1);
        var_s0_2 += 1;
    } while (var_s0_2 < 2);
    memset_00125858(new_var = D_00542810, 0, 0x9B0);
    func_0024D2B0();
    func_002575F0();
    func_00260870();
    func_002D27C0();
}
