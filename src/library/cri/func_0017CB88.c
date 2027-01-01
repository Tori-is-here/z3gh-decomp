#include "common.h"

void func_0017CB88(s32 *arg0, const s32 *arg1, u32 arg2)
{
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u32 rest;

    for (rest = arg2 & 15; rest != 0; rest--)
        *arg0++ = *arg1++;
    for (arg2 >>= 4; arg2 != 0; arg2--) {
        a = *arg1++;
        b = *arg1++;
        c = *arg1++;
        d = *arg1++;
        arg0[0] = a;
        arg0[1] = b;
        arg0[2] = c;
        arg0[3] = d;
        a = *arg1++;
        b = *arg1++;
        c = *arg1++;
        d = *arg1++;
        arg0[4] = a;
        arg0[5] = b;
        arg0[6] = c;
        arg0[7] = d;
        a = *arg1++;
        b = *arg1++;
        c = *arg1++;
        d = *arg1++;
        arg0[8] = a;
        arg0[9] = b;
        arg0[10] = c;
        arg0[11] = d;
        a = *arg1++;
        b = *arg1++;
        c = *arg1++;
        d = *arg1++;
        arg0[12] = a;
        arg0[13] = b;
        arg0[14] = c;
        arg0[15] = d;
        arg0 += 16;
    }
}
