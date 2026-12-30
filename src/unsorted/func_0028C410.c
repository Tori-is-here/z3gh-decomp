#include "m2c_prelude.h"

M2C_UNK func_0028C2C0();
M2C_UNK memset_00125858();

void func_0028C410(void *arg0, u32 arg1)
{
    int var_a3;
    s32 temp_a1;
    u8 temp_a2;
    s32 var_s0;
    u8 *var_a2;
    s8 *new_var;
    *((u16 *)(((s8 *)arg0) + 0x23E)) = arg1;
    var_s0 = 0;
    *((u16 *)(((s8 *)arg0) + 0x240)) = arg1;
    memset_00125858(((u8 *)arg0) + 0x242, -1, 0x1A);
    new_var = arg0;
    var_a3 = 0;
    var_a2 = arg0;
    do {
        if (*((u16 *)(new_var + 0x23E)) & 1 << var_a3) {
            *((s16 *)(var_a2 + 0x242)) = var_a3;
            var_s0 += 1;
            var_a2 += 2;
        }
        var_a3 += 1;
    } while (var_a3 < 0xD);
    *(new_var + 0x261) = var_s0;
    temp_a2 = *((u8 *)(new_var + 0x261));
    temp_a1 = temp_a2 * 0xC;
    *((s32 *)(new_var + 0x278)) = 0x10000 / temp_a1;
    if (*((u8 *)(new_var + 0x262)) == 2) {
        func_0028C2C0(arg0);
    }
}
