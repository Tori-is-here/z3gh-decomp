#include "common.h"

extern s32 D_003D9B00;
extern s32 D_003D9B20;
extern s32 D_004392A0;

s32 func_00171B10(s32 arg0)
{
    s32 i;
    s32 (*temp_v0)(s32);
    s32 *temp_a0;
    s32 *temp_s1;
    s32 temp_s4;
    s32 temp_v0_2;
    s32 var_s3;

    temp_s4 = arg0 * 4;
    temp_s1 = (u8 *)&D_003D9B20 + temp_s4;
    var_s3 = 0;
    for (i = 0; i < 6; i++) {
        temp_v0 = (*(s32(**)(s32))((u8 *)((u8 *)((u8 *)&D_004392A0 + (arg0 * 0x30)) + i * 8)));
        if (temp_v0 != 0) {
            *temp_s1 = 1;
            temp_v0_2 = temp_v0((*(s32 *)((u8 *)((u8 *)((u8 *)&D_004392A0 + (arg0 * 0x30)) + i * 8) + 4)));
            *temp_s1 = 0;
            var_s3 |= temp_v0_2;
        }
    }
    temp_a0 = (u8 *)&D_003D9B00 + temp_s4;
    *temp_a0 += 1;
    return var_s3;
}
