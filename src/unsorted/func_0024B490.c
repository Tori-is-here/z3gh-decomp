#include "m2c_prelude.h"

M2C_UNK func_00217410();
M2C_UNK func_00257490();
M2C_UNK retire_tcb_record();
extern void *D_00427A5C;

void func_0024B490(void *arg0)
{
    u8 *temp_a0;
    s32 temp_a1;
    s8 *new_var3;
    void *new_var;
    u8 *temp_v1;
    u8 *new_var2;
    if (*((s32 *)(((s8 *)arg0) + 0xB9C)) == 0x2A) {
        func_00257490(1, arg0, 0);
        func_00217410(*((s16 *)((new_var3 = (s8 *)(new_var = arg0)) + 0x1350)), 0x800, 0xC6);
        temp_a1 = (s32)(*((s32 *)(((s8 *)arg0) + 0x1350)));
        temp_v1 = ((u8 *)D_00427A5C) + temp_a1 * 0x480;
        new_var2 = temp_v1 + 0x10;
        temp_a0 = (u8 *)(*((s32 *)(((s8 *)temp_v1) + 0x34)));
        if (temp_a0 != 0) {
            retire_tcb_record(temp_a0, temp_a1);
            *((s32 *)(((s8 *)new_var2) + 0x24)) = 0;
        }
        *((s16 *)(((s8 *)D_00427A5C) + 0x91A)) = 0;
    }
}
