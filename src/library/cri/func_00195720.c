/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00196650(u8 *, s32 *);
void func_0019F518(s32 *, s32 *, s32 *);
s32 func_00195720(u8 *p)
{
    s32 buf[8];
    s32 a, b;
    u8 *q = p + 0xCFC;
    if (*(s32 *)(p + 0xD28) == 0) {
        return 0;
    }
    func_00196650(p + 0xD2C, buf);
    buf[6] = 0;
    func_0019F518(buf, &a, &b);
    return a - *(s32 *)(q + 0x24);
}
