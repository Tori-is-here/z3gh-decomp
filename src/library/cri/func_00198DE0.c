/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 pad;
    u8 body[0x58];
} E5C;
typedef struct {
    u8 b[0xDC];
} EDC;
u8 *func_00198DE0(u8 *a0, u8 *a1)
{
    E5C *e = (E5C *)(a0 + 0x1620);
    EDC *t = (EDC *)(*(u8 **)(a0 + 0x1C70) + 0x16C);
    s32 i;

    for (i = 0; i < 16; i++, e++, t++) {
        if (e->body == a1) {
            return t->b;
        }
    }
    return 0;
}
