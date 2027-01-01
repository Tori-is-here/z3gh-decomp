#include "common.h"

s32 func_00161118(const u8 *, s32, void *);
s32 func_00191D58(s32, s32);

u8 *func_0018D228(s32 arg0, u8 *arg1, s32 arg2)
{
    s32 info[4];
    u16 found = 0;
    u8 *q;
    u8 *end = arg1 + arg2;
    u8 *best = 0;
    u8 *last = 0;
    u8 *p = arg1;

    for (; p < arg1 + 36; p += 2) {
        found = 0;
        /* the first byte with its top bit set */
        for (q = p; q < end; q += 18) {
            if (*(s8 *)q < 0) {
                found = 1;
                if (func_00161118(q, 18, info) != 0 && q > last) {
                    last = q;
                    best = p;
                }
                break;
            }
        }

        do {
            if (found == 0)
                return p;
        } while (0);
    }

    if (found != 0) {
        if (best == 0) {
            func_00191D58(arg0, 0xFF000C0A);
            return arg1;
        }
        do {
            do {
                p = best;
            } while (0);
        } while (0);
    }
    return p;
}
