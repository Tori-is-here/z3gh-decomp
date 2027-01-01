#include "common.h"

void func_00182CE8(void *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
void func_00182E20(void *, s32 *, s32 *);
s32 func_00182F70(void *, s32 *, s32 *);
s32 func_00182F90(void);

s32 func_00182F98(void *arg0)
{
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 i;
    s32 j;
    s32 size;
    s32 rest;
    s32 total;

    func_00182CE8(arg0, &a, &b, &c, &d, &e, &f);
    func_00182E20(arg0, &g, &h);
    size = func_00182F70(arg0, &i, &j);
    rest = func_00182F90();
    c = b + c + d;
    d = c + 64;
    d += size;
    d += a + e;
    g += 64;
    h += f;
    d += g + h;
    d += rest;
    return d + 0x800;
}
