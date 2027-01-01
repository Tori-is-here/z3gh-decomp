/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct MpsPackHd_BF88 {
    int u0;
    int u1;
    int muxRate;
} MpsPackHd_BF88;
void *func_0017EF90(void);
int func_0017CE98(void *mps, unsigned char *data, int len, int *consumed, int *flags);
void func_0017E988(void *mps, MpsPackHd_BF88 *hd);
int func_0017F120(void *mps);
void func_00190690(unsigned char *pack, int size, int *muxRate)
{
    MpsPackHd_BF88 hd;
    int consumed;
    int flags;
    void *mps;

    mps = func_0017EF90();
    if (mps != 0) {
        func_0017CE98(mps, pack, size, &consumed, &flags);
        if (flags & 0x10000) {
            func_0017E988(mps, &hd);
            func_0017F120(mps);
            *muxRate = hd.muxRate;
        }
    }
}
