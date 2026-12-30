#include "m2c_prelude.h"

M2C_UNK func_0020B530();
M2C_UNK func_00244FC0();
M2C_UNK func_00247620();
M2C_UNK func_002C60F0();
extern u8 *D_00427A54;
extern u8 *D_00427D24;
extern f32 D_004D3468[];

void func_002C77F0(u8 *arg0)
{
    f32 temp_f1;
    s8 *new_var2;
    s8 *new_var3;
    f32 temp_f5;
    u8 *temp_s0;
    temp_s0 = D_00427A54;
    if (*((s16 *)(temp_s0 + 0x100)) != 1) {
        return;
    }
    if (*((s32 *)(D_00427D24 + 0x1C0)) & 1) {
        func_002C60F0(*(*((s32 **)(arg0 + 0x25C))));
        temp_f5 = *((s32 *)(arg0 + 0x298));
        temp_f5 = temp_f5 / 99.0f;
        *((f32 *)(((s8 *)D_00427D24) + 0x1C4)) = *((f32 *)(((s8 *)D_00427D24) + 0x1C4)) + 0.02f * *D_004D3468;
        new_var3 = ((s8 *)D_00427D24) + 0x1C4;
        temp_f1 = *((f32 *)new_var3);
        new_var2 = (s8 *)temp_s0;
        if (!(temp_f1 <= 1.0f)) {
            *((f32 *)new_var3) = 1.0f;
            *((f32 *)(new_var2 + 0x24)) = temp_f5;
        } else {
            *((f32 *)(temp_s0 + 0x24)) = temp_f1 * temp_f5;
        }
        if (!(*((f32 *)(new_var2 + 0x24)) <= 1.0f)) {
            *((f32 *)(new_var2 + 0x24)) = 1.0f;
        }
        func_00247620(0);
        func_00244FC0(0, *(((s8 *)temp_s0) + 0x39));
        func_0020B530(0x400010, 1);
    }
}
