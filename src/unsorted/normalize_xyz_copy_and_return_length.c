#include "m2c_prelude.h"

asm f32 normalize_xyz_copy_and_return_length(void *dst, const void *src)
{
    lqc2 vf1, 0(a1)
    vmul.xyz vf2, vf1, vf1
    vaddy.x vf2, vf2, vf2y
    vaddz.x vf2, vf2, vf2z
    qmfc2 at, vf2
    mtc1 at, f0
    vrsqrt Q, vf0w, vf2x
    vwaitq
    vmulq.xyz vf1, vf1, Q
    sqc2 vf1, 0(a0)
    jr ra
    sqrt.s f0, f0
}
