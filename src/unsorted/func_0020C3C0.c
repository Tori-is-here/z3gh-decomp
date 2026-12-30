#include "m2c_prelude.h"

extern u8 D_004D3470[], D_004D3480[], D_004D3490[];
extern u8 D_004D34A0[], D_004D34B0[], D_004D34C0[];
void func_0020C4E0(const void *matrix);

void func_0020C3C0(const void *matrix)
{
    u8 *dst = D_004D34A0;
    u8 *src = D_004D3470;
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
    dst = D_004D34B0;
    src = D_004D3480;
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
    dst = D_004D34C0;
    src = D_004D3490;
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
    func_0020C4E0(matrix);
}
