#include "m2c_prelude.h"

M2C_UNK func_002EEE80();
M2C_UNK memset_00125858();

void func_002EEFD0(void *arg0, u16 arg1)
{
    int var_a3;
    s32 temp_a1;
    u8 temp_a2;
    s8 *new_var;
    int var_s0;
    u16 *var_a2;
    *((u16 *)(((s8 *)arg0) + 0xE6)) = arg1;
    var_s0 = 0;
    *((u16 *)(((s8 *)arg0) + 0xE8)) = arg1;
    new_var = arg0;
    memset_00125858(((u8 *)arg0) + 0xEA, -1, 0x1A);
    var_a3 = 0;
    var_a2 = arg0;
    do {
        if (*((u16 *)(new_var + (0xE6 & 0xFFu))) & 1 << var_a3) {
            *((s16 *)(((s8 *)var_a2) + 0xEA)) = var_a3;
            var_s0 += 1;
            var_a2 += 1;
        }
        var_a3 += 1;
    } while (var_a3 < 0xD);
    *(new_var + 0x107) = var_s0;
    temp_a2 = *((u8 *)(new_var + 0x107));
    temp_a1 = temp_a2 * 0xC;
    *((s32 *)(new_var + 0x118)) = 0x10000 / temp_a1;
    if (*((u8 *)(new_var + 0x108)) == 2) {
        func_002EEE80(arg0);
    }
}
