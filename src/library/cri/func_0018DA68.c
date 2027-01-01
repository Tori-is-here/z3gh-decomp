/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 w[7];
} W7_9360;
typedef struct {
    s64 v;
    s64 d;
} T_9360;
extern W7_9360 D_00444FD0;
s32 func_00191D58(void *, s32);
s32 func_0019E0E8(void *, s32);
void func_001A08B0(void *);
void func_001A09D0(void *, s32);
void func_001A09D8(void *, T_9360 *);
void func_001A09F0(void *, T_9360 *);
void func_001A0A08(void *, T_9360 *);
void func_001A0A20(void *, T_9360 *);
void func_001A0A38(void *, s32);
void func_001A6158(s32);
void func_0018CDB0();
s32 func_0018DA68(void *ply, s32 *p)
{
    T_9360 t[4];
    void *m;
    if ((D_00444FD0.w[2] == 0) || (D_00444FD0.w[6] == 0)) {
        return func_00191D58(ply, 0xFF000C06);
    }
    *((W7_9360 *)(p + 2)) = D_00444FD0;
    p[0] = 0;
    p[1] = 0;
    p[9] = -1;
    p[10] = 1;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    p[14] = 0;
    p[15] = (s32)func_0018CDB0;
    p[16] = 0;
    p[17] = -1;
    p[18] = 0;
    p[19] = 0;
    m = (u8 *)ply + 0xFA0;
    t[0].v = func_0019E0E8(ply, 0x3F);
    t[0].d = 1000000;
    t[1].v = func_0019E0E8(ply, 0x40);
    t[1].d = 1000000;
    t[2].v = func_0019E0E8(ply, 0x41);
    t[2].d = 1000000;
    t[3].v = func_0019E0E8(ply, 0x42);
    t[3].d = 1000000;
    func_001A08B0(m);
    func_001A09D0(m, func_0019E0E8(ply, 0x48));
    func_001A09D8(m, &t[0]);
    func_001A09F0(m, &t[1]);
    func_001A0A08(m, &t[2]);
    func_001A0A20(m, &t[3]);
    func_001A0A38(m, func_0019E0E8(ply, 0x3E));
    func_001A6158(func_0019E0E8(ply, 0x3D));
    return 0;
}
