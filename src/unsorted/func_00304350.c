#include "m2c_prelude.h"

M2C_UNK func_00303410();
void func_00303540(u8 *wheel);
void func_00303680(u8 *wheel);
M2C_UNK func_00303DB0();
extern M2C_UNK func_00304170[];
extern void func_00304020();

void func_00304350(u8 *arg0, s64 arg1, s32 arg2)
{
    s32 var_a0;
    s32 var_a0_2;
    s64 temp_v0;
    float new_var2;
    float new_var6;
    float new_var7;
    s8 *new_var5;
    s8 *new_var;
    u8 *temp_s0;
    u8 *var_v1;
    float new_var3;
    u8 *var_v1_2;
    temp_v0 = arg1 << 0x30 >> 0x30;
    temp_s0 = *((u8 **)(arg0 + 0x30));
    switch (temp_v0) {
    case 1:
        func_00303680(temp_s0);
        break;

    case 2:
        func_00303540(temp_s0);
        break;

    case 3:
        func_00303680(temp_s0);
        new_var6 = 0.5f;
        new_var = (s8 *)temp_s0;
        new_var = new_var + 0xC;
        new_var3 = 2.0f;
        for (var_a0 = 0; var_a0 < *new_var; var_a0 += 1) {
            var_v1 = temp_s0 + var_a0 * 0x1c;
            *((s16 *)(var_v1 + 0x3a)) = *((s16 *)(var_v1 + 0x3a)) * new_var3;
        }

        *((f32 *)(temp_s0 + 0x20)) = *((f32 *)(temp_s0 + 0x20)) * new_var6;
        break;

    case 4:
        func_00303540(temp_s0);
        new_var2 = 2.0f;
        new_var5 = (s8 *)temp_s0;
        for (var_a0_2 = 0; var_a0_2 < *(new_var5 + 0xC); var_a0_2 += 1) {
            var_v1_2 = temp_s0 + var_a0_2 * 0x1c;
            *((s16 *)(var_v1_2 + 0x3a)) = *((s16 *)(var_v1_2 + 0x3a)) * new_var2;
        }

        *((f32 *)(temp_s0 + 0x20)) = *((f32 *)(temp_s0 + 0x20)) * (new_var7 = 0.5f);
        break;

    case 5:
        func_00303410(temp_s0, 0x26);
        break;

    case 6:
        func_00303410(temp_s0, arg2);
        break;
    }

    func_00303DB0(temp_s0);
    if (!(*((f32 *)(temp_s0 + 0x20)) <= 0.0f)) {
        temp_s0[0xA] = 2;
        *((M2C_UNK **)(arg0 + 0x1C)) = (&func_00304020 == 0) ? (0) : ((M2C_UNK *)(&func_00304020));
    } else {
        temp_s0[0xA] = 1;
        *((M2C_UNK **)(arg0 + 0x1C)) = (func_00304170 == 0) ? (0) : (func_00304170);
    }
}
