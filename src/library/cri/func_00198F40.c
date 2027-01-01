/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    u8 pad[0xD4];
} SfdEnt_x00194838;
typedef struct {
    u8 pad[0x168];
    s32 n;
    SfdEnt_x00194838 e[1];
} SfdTab_x00194838;
void func_00192010(s32 *);
void func_00192028(s32 *);
SfdEnt_x00194838 *func_00198F40(s32 a0)
{
    s32 buf[4];
    SfdTab_x00194838 *t;
    SfdEnt_x00194838 *e;
    s32 i, n;

    func_00192010(buf);
    t = *(SfdTab_x00194838 **)(a0 + 0x1C70);
    n = t->n;
    e = t->e;
    for (i = 0; i < n; i++, e++) {
        if (e->a == 0 && e->b == 0) {
            e->a = 1;
            break;
        }
    }
    if (i == n) {
        e = 0;
    }
    func_00192028(buf);
    return e;
}
