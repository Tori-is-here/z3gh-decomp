#include "m2c_prelude.h"

M2C_UNK func_002F5270();
M2C_UNK func_002F53D0();
s32 func_002F55B0();
M2C_UNK func_002F5800();
extern void (*const D_0040F6E0[])();
extern u8 *D_00428160;
extern u8 *D_004284E8;
extern M2C_UNK D_0058664E[];

void func_002D40B0(void)
{
    s32 var_a0;
    u32 var_s1;
    s32 new_var3;
    u8 *temp_s0;
    temp_s0 = D_004284E8;
    var_s1 = 0;
    if (!(*((f32 *)(temp_s0 + 0x18)) <= 5.0f)) {
        var_s1 = *((u16 *)(((u8 *)D_0058664E) + ((*((s16 *)(*((u8 **)temp_s0) + 0x13A4)) * 3 << 3) -
                                                     *((s16 *)(*((u8 **)temp_s0) + 0x13A4))
                                                 << 3))) &
                 0xFFFFu;
    }
    func_002F53D0(var_s1 & 0x4000);
    new_var3 = func_002F55B0();
    var_a0 = new_var3;
    if (var_a0 == 0 && var_s1 & 8) {
        func_002F5270(var_a0);
        var_a0 = 1;
    }
    if (var_a0 != 0) {
        func_002F5800(var_a0);
        if (*((s32 *)(temp_s0 + 0xC)) != *((s32 *)(temp_s0 + 0x14))) {
            if (D_004284E8 != 0) {
                temp_s0 = D_004284E8;
                *((s32 *)(temp_s0 + 8)) = 1;
                *((f32 *)(temp_s0 + 0x1C)) = -(*((f32 *)(D_00428160 + 0x8930)));
                *((f32 *)(temp_s0 + 0x18)) = 0.0f;
                D_0040F6E0[*((s32 *)(temp_s0 + 8))]();
            }
        } else {
            if ((temp_s0 = D_004284E8) != 0 & ((char)0xFFu)) {
                *((s32 *)(temp_s0 + 8)) = 4;
                *((f32 *)(temp_s0 + 0x1C)) = -(*((f32 *)(D_00428160 + 0x8930)));
                *((f32 *)(temp_s0 + 0x18)) = 0.0f;
                D_0040F6E0[*((s32 *)(temp_s0 + 8))]();
            }
        }
    }
}
