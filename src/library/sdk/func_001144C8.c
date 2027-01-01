/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00114480(s32, s32, s32 *);
s32 func_001145C8(s32, s32);
extern u32 D_003A3738;
extern s32 D_003A3740;
extern s32 func_00114408;
extern s32 func_00114440;
void func_001144C8(void)
{
    s32 var_s2;
    s32 var_s3;
    s32 var_v0;
    u32 var_s0;
    u32 var_s1;
    func_001145C8(*((s32 *)(((u8 *)(&D_003A3740)) + 0)), *((s32 *)(((u8 *)(&D_003A3740)) + 4)));
    func_001145C8(*((s32 *)(((u8 *)(&D_003A3740)) + 8)), *((s32 *)(((u8 *)(&D_003A3740)) + 0xC)));
    var_s3 = func_00114480(0x80000000, 0x80080000, &func_00114440);
    var_s1 = var_s3 - 0x20C;
    var_s2 = func_00114480(0x80000000, 0x80080000, &func_00114408);
    var_s0 = var_s2 - 0x168;
    if (var_s1 != var_s0) {
        ;
        do {
            if ((var_s1 < var_s0) != 0) {
                var_s3 = func_00114480(var_s3 + 4, 0x80080000, &func_00114440);
                var_s1 = var_s3 - 0x20C;
            } else {
                var_s2 = func_00114480(var_s2 + 4, 0x80080000, &func_00114408);
                var_s0 = var_s2 - 0x168;
            }
            var_v0 = var_s1 < var_s0;
        } while (var_s1 != var_s0);
    }
    D_003A3738 = var_s1;
}
