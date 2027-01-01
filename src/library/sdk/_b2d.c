/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc/ico_mprec.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libc/stdlib/mprec.c, MIT); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

struct _Bigint {
    struct _Bigint *_next;
    int _k;
    int _maxwds;
    int _sign;
    int _wds;
    unsigned int _x[1];
};
typedef struct _Bigint _Bigint;
int _hi0bits(unsigned int x);
typedef union {
    double d;
    unsigned int i[2];
} MpDouble;
double _b2d(_Bigint *a, int *e)
{
    unsigned int *xa, *xa0, w, y, z;
    int k;
    MpDouble d;

    xa0 = a->_x;
    xa = xa0 + a->_wds;
    y = *--xa;
    k = _hi0bits(y);
    *e = 32 - k;
    if (k < 11) {
        ((d).i[1]) = 0x3FF00000 | y >> (11 - k);
        w = xa > xa0 ? *--xa : 0;
        ((d).i[0]) = y << (21 + k) | w >> (11 - k);
    } else {
        z = xa > xa0 ? *--xa : 0;
        k -= 11;
        if (k != 0) {
            ((d).i[1]) = 0x3FF00000 | y << k | z >> (32 - k);
            y = xa > xa0 ? *--xa : 0;
            ((d).i[0]) = z << k | y >> (32 - k);
        } else {
            ((d).i[1]) = 0x3FF00000 | y;
            ((d).i[0]) = z;
        }
    }
    return d.d;
}
