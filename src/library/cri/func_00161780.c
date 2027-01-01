/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0015B100(s32, s32);
s32 func_0015B1D8(s32, s32 *, void *);
s32 func_0015B1E8(s32, s32);
s32 func_0015B1F8(s32, s32);
s32 func_0015B208(s32, s32);
s32 func_0015B308(s32);
s32 func_0015B320(s32);
s32 func_0015B350(s32);
s32 func_0015B4D8(s32);
extern s32 adxt_trap_entry;
void func_00161780(u8 *arg0)
{
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_s4;

    temp_s1 = *(s32 *)((u8 *)arg0 + 4);
    temp_s3 = func_0015B308(temp_s1);
    temp_s4 = func_0015B320(temp_s1);
    temp_s0 = func_0015B350(temp_s1);
    func_0015B4D8(temp_s1);
    temp_s0_2 = temp_s0 - temp_s3;
    func_0015B1F8(temp_s1, 0);
    *(s32 *)((u8 *)arg0 + 0x90) = temp_s0_2;
    func_0015B1E8(temp_s1, temp_s0_2);
    func_0015B208(temp_s1, temp_s4);
    func_0015B100(temp_s1, temp_s3);
    func_0015B1D8(temp_s1, &adxt_trap_entry, arg0);
}
