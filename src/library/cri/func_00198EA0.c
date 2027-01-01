/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 st;
    u8 pad[0xD8];
} SfdEnt_x00194798;
typedef struct {
    u8 pad[0x7C];
    s32 mode;
    u8 pad2[0xE8];
    s32 n;
    SfdEnt_x00194798 e[1];
} SfdTab_x00194798;
void func_00192010(s32 *);
void func_00192028(s32 *);
s32 func_00198EA0(s32 a0)
{
    s32 buf[4];
    SfdTab_x00194798 *t;
    SfdEnt_x00194798 *e;
    s32 i, n;

    func_00192010(buf);
    t = *(SfdTab_x00194798 **)(a0 + 0x1C70);
    n = 0;
    e = t->e;
    for (i = 0; i < t->n; i++, e++) {
        if (e->st == 2 || e->st == 4) {
            n++;
        }
    }
    if (t->mode == 1 && n == 0) {
        n = -1;
    }
    func_00192028(buf);
    return n;
}
