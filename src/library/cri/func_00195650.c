/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    u8 pad[0x78];
    s32 f78;
    u8 pad2[0xC];
    s32 f88;
} SfdT_x00190F48;
s32 func_0019E0E8(s32, s32);
s32 func_00195720(s32);
s32 func_00195780(s32);
void func_0018FFF8(s32, s32);
s32 func_00199EC0(s32);
s32 func_0019A7E8(s32);
void func_0019E718(void *, s32);
s32 func_00195650(s32 a0)
{
    u8 *h = (u8 *)a0 + 0xCC0;
    SfdT_x00190F48 *t = *(SfdT_x00190F48 **)(a0 + 0x1C70);
    s32 n;

    if (func_0019E0E8(a0, 6) == 0) {
        n = func_00195720(a0);
    } else {
        n = func_00195780(a0);
        if (n < 0) {
            return -1;
        }
    }
    if (n > 0) {
        func_0018FFF8(a0, n);
        t->f88++;
        if (func_00199EC0(a0) != 0) {
            *(s32 *)(h + 0x154) = func_0019A7E8(a0) + 1;
        }
    }
    func_0019E718(h + 0x3C, 0x7FFFFFFF);
    func_0019E718(h + 0x68, -1);
    t->f78 = 0xC0;
    return 0;
}
