/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 w[6];
} SfdW6_x0018A900_;
void func_00192010(void *);
void func_00192028(void *);
void func_0018F0A8(u8 *);
void func_0019CB58(u8 *);
void func_0018F008(u8 *o, SfdW6_x0018A900_ *src, s32 *p2, s32 v)
{
    s32 lk[4];

    func_00192010(lk);
    p2[1] = v;
    *(SfdW6_x0018A900_ *)o = *src;
    func_0018F0A8(o + 0x18);
    *(s32 *)(o + 0x20) = 0;
    *(s32 *)(o + 0x24) = 0;
    func_0019CB58(o + 0x28);
    func_00192028(lk);
}
