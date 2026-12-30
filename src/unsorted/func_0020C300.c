#include "m2c_prelude.h"

extern u128 D_004D3470[], D_004D3480[], D_004D3490[];
extern const u128 D_004D34A0[], D_004D34B0[], D_004D34C0[];

void func_0020C300(void)
{
    u128 *dst = D_004D3470;
    const u128 *src;
    src = D_004D34A0;
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
    dst = D_004D3480;
    src = D_004D34B0;
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
    dst = D_004D3490;
    src = D_004D34C0;
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
}
