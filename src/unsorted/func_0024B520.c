#include "m2c_prelude.h"

M2C_UNK func_00217410();
M2C_UNK memset_00125858();
u8 * register_tcb(void *, s32, s32, s32, s32, u8 *);
M2C_UNK retire_tcb_record();
extern u8 *D_00427A5C;
extern s8 D_00428074;
extern u8 *D_00428160;
extern void func_00248A10();
extern u8 D_00422338[];

void func_0024B520(u8 *arg0)
{
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_a0;
    u8 *temp_s0;
    u8 *temp_v1;
    u8 *new_var2;
    u8 *temp_v0;
    s8 *new_var3;
    new_var2 = arg0;
    if (*((s32 *)(arg0 + 0xB9C)) == 0x2A) {
        *((s16 *)(D_00427A5C + 0x91A)) = 0;
        temp_v0 = D_00427A5C + *((s32 *)(new_var2 + 0x1350)) * 0x480;
        temp_a0 = *((s32 *)(temp_v0 + 0x34));
        temp_s0 = temp_v0 + 0x10;
        if (((void *)temp_a0) != 0) {
            retire_tcb_record(temp_a0);
            *((s32 *)(temp_s0 + 0x24)) = 0;
        }
        func_00217410((s16)(*((s32 *)(new_var2 + 0x1350))), 0x800, 0xC6);
        temp_v1 = D_00427A5C + *((s32 *)(new_var2 + 0x1350)) * 0x480;
        temp_s0 = temp_v1 + 0x10;
        temp_a0 = *((s32 *)(temp_v1 + 0x34));
        new_var3 = (s8 *)temp_s0;
        if (temp_a0 == 0) {
            *((u8 **)(new_var3 + 0x24)) = register_tcb(func_00248A10, 0, 0x5900, 0x400, 0x800002, D_00422338);
            temp_v1 = *((u8 **)(new_var3 + 0x24));
            if (temp_v1 != 0) {
                temp_s0 = temp_v1 + 0x30;
                memset_00125858(temp_s0, 0, 0x18);
                *((s32 *)(temp_s0 + 0x10)) = 0;
                if (D_00428160 != 0) {
                    var_f1 = *((f32 *)(D_00428160 + 0x8930));
                } else {
                    var_f1 = (D_00428074 != 3) ? (1.0f) : (1.2f);
                }
                *((f32 *)(temp_s0 + 0x14)) = 800.0f * var_f1;
                if (D_00428160 != 0) {
                    var_f1_2 = *((f32 *)(D_00428160 + 0x8930));
                } else {
                    var_f1_2 = (D_00428074 != 3) ? (1.0f) : (1.2f);
                }
                *((f32 *)(temp_s0 + 0xC)) = 400.0f * var_f1_2;
                *((u8 **)temp_s0) = new_var2;
            }
        }
    }
}
