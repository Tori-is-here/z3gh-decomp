/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0019E0E8(void *, s32);
s32 func_00192CE0(void *, s32);
s32 func_0019A458(void *, char *, s32);
s32 func_00193000(void *, s32, char *, s32, s32);
void func_0019A4C8(void *, s32);
void func_0019A7F8(void *, char *, s32);
s32 func_00192B08(u8 *a0, s32 a1, char *buf, s32 len, s32 t)
{
    u8 *s;
    u8 *o;
    s32 r;
    s32 n;
    s32 x;

    if (func_0019E0E8(a0, 5) == 0)
        return 1;
    s = a0 + 0x1C24;
    o = *(u8 **)(s + 8);
    if (*(s32 *)(o + 0x28) == -1)
        *(s32 *)(o + 0x28) = func_00192CE0(a0, a1);
    if (*(s32 *)(o + 0x20) == -1)
        *(s32 *)(o + 0x20) = a1;
    r = func_0019E0E8(a0, 0x1D);
    if (r != -1) {
        if (func_0019E0E8(a0, 0x37) != 0 ? a1 < *(s32 *)(o + 0x18) : a1 == *(s32 *)(o + 0x20)) {
            if (*(s32 *)(o + 0x28) != r && len >= 4 && buf[0] == 0 && buf[1] == 0 && ((u8 *)buf)[2] == 1 &&
                (((u8 *)buf)[3] == 0xB3 || ((u8 *)buf)[3] == 0xB8)) {
                *(s32 *)(o + 0x28) = r;
            }
        }
    }
    *(s32 *)(o + 0x18) = a1;
    if (*(s32 *)(o + 0x28) != a1)
        return 1;
    len = func_0019A458(a0, buf, len);
    if (len <= 0)
        return 0;
    x = func_00193000(a0, *(s32 *)(s + 0x14), buf, len, t);
    if (x != 1) {
        func_0019A4C8(a0, len);
    } else {
        func_0019A7F8(a0, buf, len);
    }
    return x;
}
