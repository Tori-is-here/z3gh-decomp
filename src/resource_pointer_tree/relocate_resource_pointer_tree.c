#include "m2c_prelude.h"

M2C_UNK func_0022BB50();

extern void relocate_resource_pointer_tree();
void relocate_resource_pointer_tree(s32 arg0, u8 *arg1)
{
    s32 temp_v1;
    s8 *new_var6;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_2;
    s8 *new_var;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s8 *new_var3;
    s32 temp_v1_9;
    u8 *temp_s0;
    u8 *new_var4;
    u8 *temp_s0_2;
    s8 *new_var5;
    s32 temp_v1_3;
    temp_v1 = *((s32 *)((new_var5 = arg1) + 0xC));
    if (((void *)temp_v1) != 0) {
        *((s32 *)(new_var5 + 0xC)) = arg0 + temp_v1;
    }
    temp_v1_2 = *((s32 *)(arg1 + 0x10));
    if (((void *)temp_v1_2) != 0) {
        *((s32 *)(new_var5 + 0x10)) = arg0 + temp_v1_2;
    }
    temp_v1_3 = *((s32 *)(new_var5 + 8));
    if (((void *)temp_v1_3) != 0) {
        *((u8 **)(new_var5 + 8)) = (u8 *)(arg0 + temp_v1_3);
        new_var4 = *((u8 **)(new_var5 + 8));
        temp_s0 = *((u8 **)(arg1 + 8));
        temp_v1_4 = *((s32 *)(temp_s0 + 0xC));
        if (((void *)temp_v1_4) != 0) {
            *((s32 *)(*((u8 **)(arg1 + 8)) + 0xC)) = arg0 + temp_v1_4;
        }
        temp_v1_5 = *((s32 *)(temp_s0 + 0x10));
        new_var6 = temp_s0;
        if (((void *)temp_v1_5) != 0) {
            *((s32 *)(new_var4 + 0x10)) = arg0 + temp_v1_5;
        }
        temp_v1_6 = *((s32 *)(new_var6 + 8));
        if (((void *)temp_v1_6) != 0) {
            *((s32 *)(new_var6 + 8)) = arg0 + temp_v1_6;
            func_0022BB50(arg0, *((s32 *)(temp_s0 + 8)));
        }
        temp_v1_7 = *((s64 *)(new_var6 + 4));
        if (temp_v1_7 != 0) {
            *((s32 *)(temp_s0 + 4)) = arg0 + temp_v1_7;
            func_0022BB50(arg0, *((s32 *)(new_var6 + 4)));
        }
    }
    temp_v1 = *((s32 *)(arg1 + 4));
    new_var3 = arg1;
    if (temp_v1 != 0) {
        *((u8 **)(new_var3 + 4)) = (u8 *)(arg0 + temp_v1);
        temp_s0_2 = *((u8 **)(new_var3 + 4));
        new_var = temp_s0_2;
        temp_v1_9 = *((s32 *)(new_var + 0xC));
        if (((void *)temp_v1_9) != 0) {
            *((s32 *)(temp_s0_2 + 0xC)) = arg0 + temp_v1_9;
        }
        temp_v1_10 = *((s32 *)(new_var + 0x10));
        if (((void *)temp_v1_10) != 0) {
            *((s32 *)(temp_s0_2 + 0x10)) = arg0 + temp_v1_10;
        }
        temp_v1_11 = *((s64 *)(new_var + 8));
        if (((void *)temp_v1_11) != 0) {
            *((s32 *)(temp_s0_2 + 8)) = arg0 + temp_v1_11;
            func_0022BB50(arg0, *((s32 *)(new_var + 8)));
        }
        temp_v1_12 = *((s64 *)(new_var + 4));
        if (temp_v1_12 != 0) {
            *((s32 *)(new_var + 4)) = arg0 + temp_v1_12;
            func_0022BB50(arg0, *((s32 *)(temp_s0_2 + 4)));
        }
    }
}
