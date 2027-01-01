/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 hn;
    u8 pad[0x30];
    s32 started;
    s32 pad38;
    void (*cb)(void);
} SfdAdx_x00189B30;
typedef struct {
    s32 on;
    s32 pad[2];
    s32 a;
    s32 b;
    s32 c;
} SfdAdxReq_x00189B30;
SfdAdxReq_x00189B30 *func_0018E2C8(s32);
void func_00157908(s32, s32, s32, s32);
void func_00160FD0(s32, s32);
void func_0018D348(void);
s32 func_0018E238(s32 a0)
{
    SfdAdxReq_x00189B30 *r;
    SfdAdx_x00189B30 *s;
    s32 hn;

    r = func_0018E2C8(a0);
    if (r == 0) {
        return 0;
    }
    s = *(SfdAdx_x00189B30 **)(a0 + 0x1CB4);
    hn = s->hn;
    if (s->started != 0) {
        return 0;
    }
    if (r->on == 0) {
        return 0;
    }
    func_00157908(hn, r->a, r->b, r->c);
    func_00160FD0(hn, 0);
    s->started = 1;
    s->cb = func_0018D348;
    return 0;
}
