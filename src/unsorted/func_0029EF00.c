#include "m2c_prelude.h"

void func_00296760(s32 arg0, s32 arg1);
extern s32 *D_0055ECC4[];

static inline s32 *find(s32 *base, s32 key)
{
    s32 *p = (s32 *)((u8 *)base + 0x80);
    s32 i = 0;
    do {
        if (*p == key) return p;
        i++;
        p = (s32 *)((u8 *)p + 0x40);
    } while (i < 0x40);
    return 0;
}

void func_0029EF00(s32 arg0, s32 arg1)
{
    s32 *base;
    s32 *p;
    if (find(base = D_0055ECC4[0], arg1) != 0) {
        return;
    }
    p = find(base, arg0);
    if (p != 0) {
        func_00296760(arg0, arg1);
        *p = arg1;
    }
}
