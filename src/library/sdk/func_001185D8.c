/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 disable_interrupts();
s32 enable_interrupts();
s32 func_0010D3A8(s32, s32 *, s32);
extern s32 D_003A47A4;
extern s32 D_003A47C8;
extern s32 func_00118580;
extern void (*D_00478D00[])(D_00478D00);
s32 func_001185D8(void)
{
    s32 temp_s0;

    D_003A47A4 = 1;
    temp_s0 = disable_interrupts();
    func_0010D3A8(0x80000012, &func_00118580, 0);
    if (temp_s0 != 0) {
        enable_interrupts();
    }
    D_003A47A4 = 0;
    D_003A47C8 = 1;
    return 1;
}
