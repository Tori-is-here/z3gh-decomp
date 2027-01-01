#include "common.h"

extern s32 D_003A4738;
extern s32 D_003A473C;

s32 func_00117CA0(s32 arg0)
{
    s32 old = D_003A4738;
    D_003A4738 = arg0;

    __asm__ volatile("move %0, $28" : "=r"(arg0));
    D_003A473C = arg0;
    return old;
}
