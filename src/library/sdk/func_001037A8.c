/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* _motionVector: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0039db28.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void func_00104938(void *s);
extern long long func_001045A8(void *s);
int func_00104728();
void func_001037A8(char *s, int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale,
                   int full_pel_vector)
{
    int motion_code;
    int motion_residual;

    {
        long long v_;
        long long top_;
        unsigned int bp_;
        func_00104938(s);
        *(volatile unsigned int *)0x10002000 = (0x38000000);
        *(int *)(s + 0x828) = 0;
        *(int *)(s + 0x82C) = 0x30000000;
        v_ = func_001045A8(s);
        bp_ = *(volatile unsigned int *)0x10002020;
        top_ = *(volatile long long *)0x10002030;
        *(int *)(s + 0x848) = (int)top_;
        if (top_ < 0)
            *(int *)(s + 0x84C) = (0 - (bp_ & 0x1F)) & 0x1F;
        else
            *(int *)(s + 0x84C) = 0x20;
        *(int *)(s + 0x12C) = ((int)v_ == 0);
        (motion_code) = (short)v_;
    }
    if (h_r_size != 0 && motion_code != 0)
        motion_residual = func_00104728(s, h_r_size);
    else
        motion_residual = 0;
    {
        int *p;
        int lim;
        int vec;
        p = &PMV[0];
        lim = 16 << h_r_size;
        vec = full_pel_vector ? (*p >> 1) : *p;
        if (motion_code > 0) {
            vec += ((motion_code - 1) << h_r_size) + motion_residual + 1;
            if (vec >= lim)
                vec -= lim + lim;
        } else if (motion_code < 0) {
            vec -= ((-motion_code - 1) << h_r_size) + motion_residual + 1;
            if (vec < -lim)
                vec += lim + lim;
        }
        *p = full_pel_vector ? (vec << 1) : vec;
    }
    if (dmv) {
        long long v_;
        long long top_;
        unsigned int bp_;
        func_00104938(s);
        *(volatile unsigned int *)0x10002000 = (0x3C000000);
        *(int *)(s + 0x828) = 0;
        *(int *)(s + 0x82C) = 0x30000000;
        v_ = func_001045A8(s);
        bp_ = *(volatile unsigned int *)0x10002020;
        top_ = *(volatile long long *)0x10002030;
        *(int *)(s + 0x848) = (int)top_;
        if (top_ < 0)
            *(int *)(s + 0x84C) = (0 - (bp_ & 0x1F)) & 0x1F;
        else
            *(int *)(s + 0x84C) = 0x20;
        *(int *)(s + 0x12C) = ((int)v_ == 0);
        (dmvector[0]) = (short)v_;
    }

    {
        long long v_;
        long long top_;
        unsigned int bp_;
        func_00104938(s);
        *(volatile unsigned int *)0x10002000 = (0x38000000);
        *(int *)(s + 0x828) = 0;
        *(int *)(s + 0x82C) = 0x30000000;
        v_ = func_001045A8(s);
        bp_ = *(volatile unsigned int *)0x10002020;
        top_ = *(volatile long long *)0x10002030;
        *(int *)(s + 0x848) = (int)top_;
        if (top_ < 0)
            *(int *)(s + 0x84C) = (0 - (bp_ & 0x1F)) & 0x1F;
        else
            *(int *)(s + 0x84C) = 0x20;
        *(int *)(s + 0x12C) = ((int)v_ == 0);
        (motion_code) = (short)v_;
    }
    if (v_r_size != 0 && motion_code != 0)
        motion_residual = func_00104728(s, v_r_size);
    else
        motion_residual = 0;
    if (mvscale)
        PMV[1] >>= 1;
    {
        int *p;
        int lim;
        int vec;
        p = &PMV[1];
        lim = 16 << v_r_size;
        vec = full_pel_vector ? (*p >> 1) : *p;
        if (motion_code > 0) {
            vec += ((motion_code - 1) << v_r_size) + motion_residual + 1;
            if (vec >= lim)
                vec -= lim + lim;
        } else if (motion_code < 0) {
            vec -= ((-motion_code - 1) << v_r_size) + motion_residual + 1;
            if (vec < -lim)
                vec += lim + lim;
        }
        *p = full_pel_vector ? (vec << 1) : vec;
    }
    if (mvscale)
        PMV[1] <<= 1;
    if (dmv) {
        long long v_;
        long long top_;
        unsigned int bp_;
        func_00104938(s);
        *(volatile unsigned int *)0x10002000 = (0x3C000000);
        *(int *)(s + 0x828) = 0;
        *(int *)(s + 0x82C) = 0x30000000;
        v_ = func_001045A8(s);
        bp_ = *(volatile unsigned int *)0x10002020;
        top_ = *(volatile long long *)0x10002030;
        *(int *)(s + 0x848) = (int)top_;
        if (top_ < 0)
            *(int *)(s + 0x84C) = (0 - (bp_ & 0x1F)) & 0x1F;
        else
            *(int *)(s + 0x84C) = 0x20;
        *(int *)(s + 0x12C) = ((int)v_ == 0);
        (dmvector[1]) = (short)v_;
    }
}
