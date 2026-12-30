#include "m2c_prelude.h"

asm void scale_vector4(f32 scale, void *dst, const void *src)
{
    lqc2 vf1, 0(a1)
    mfc1 at, f12
    qmtc2 at, vf2
    vmulx.xyz vf1, vf1, vf2x
    jr ra
    sqc2 vf1, 0(a0)
}
