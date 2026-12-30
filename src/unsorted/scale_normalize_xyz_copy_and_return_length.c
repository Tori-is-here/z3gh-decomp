#include "m2c_prelude.h"

asm f32 scale_normalize_xyz_copy_and_return_length(f32 scale, void *dst, const void *src)
{
    lqc2 vf1, 0(a1)
    mfc1 at, f12
    qmtc2 at, vf3
    vmul.xyz vf2, vf1, vf1
    vaddy.x vf2, vf2, vf2y
    vaddz.x vf2, vf2, vf2z
    qmfc2 at, vf2
    mtc1 at, f0
    vrsqrt Q, vf0w, vf2x
    vwaitq
    vmulx.xyz vf1, vf1, vf3x
    vmulq.xyz vf1, vf1, Q
    sqc2 vf1, 0(a0)
    jr ra
    sqrt.s f0, f0
}
