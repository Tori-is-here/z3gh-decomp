/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 v[9];
} SfdC24_3b18;
typedef struct {
    s32 v[2];
} SfdC8_3b18;
typedef struct {
    s32 v[16];
} SfdC40_3b18;
typedef struct {
    u8 pad[0x54];
    void *p;
    u8 pad2[0x84];
} SfdEnt_3b18;
typedef struct {
    s32 a, b;
} SfdPair_3b18;
extern SfdC24_3b18 D_0044A988;
extern SfdC8_3b18 D_0044A9B0;
extern SfdC40_3b18 D_0044A9B8;
s32 func_00198420(void *, u8 *);
s32 func_00191D58(void *, s32);
void func_001984E8(void *, void *, s32);
void func_00198588(void *);
void func_00195C90(void *);
void func_001985A8(void *);
s32 func_00198220(void *a0, u8 *w)
{
    s32 i;

    if (func_00198420(a0, w) != 0) {
        return func_00191D58(a0, 0xFF000F15);
    }
    *(SfdC24_3b18 *)(w + 0x4) = D_0044A988;
    *(SfdC8_3b18 *)(w + 0x28) = D_0044A9B0;
    *(SfdC40_3b18 *)(w + 0x30) = D_0044A9B8;
    *(s32 *)(w + 0x74) = 5;
    *(s32 *)(w + 0x78) = 0xC0;
    *(s32 *)(w + 0x134) = 1;
    *(s32 *)(w + 0x0) = 0;
    *(s32 *)(w + 0x70) = 0;
    *(s32 *)(w + 0x130) = 0;
    *(s32 *)(w + 0x7C) = 0;
    *(s32 *)(w + 0x80) = 0;
    *(s32 *)(w + 0x158) = 0;
    *(s32 *)(w + 0x15C) = 0;
    *(s32 *)(w + 0x160) = 0;
    *(s32 *)(w + 0x164) = 0;
    func_001984E8(w + 0x16C, w + 0x30, 0x10);
    *(s32 *)(w + 0x84) = 0;
    *(s32 *)(w + 0x88) = 0;
    func_00198588(w + 0x8C);
    *(s32 *)(w + 0x10C) = -1;
    *(s32 *)(w + 0x110) = 0;
    *(s32 *)(w + 0x114) = 0x7FFFFFFF;
    func_00195C90(w + 0x118);
    func_001985A8(w + 0xF2C);
    for (i = 0; i < 16; i++) {
        ((SfdEnt_3b18 *)(w + 0x16C))[i].p = &((SfdPair_3b18 *)(w + 0xF48))[i];
    }
    return 0;
}
