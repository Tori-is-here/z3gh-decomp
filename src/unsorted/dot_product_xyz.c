#include "m2c_prelude.h"

asm f32 dot_product_xyz(const void *a, const void *b)
{
    lqc2 vf1, 0(a0)
    lqc2 vf2, 0(a1)
    vmul.xyz vf1, vf1, vf2
    vaddy.x vf1, vf1, vf1y
    vaddz.x vf1, vf1, vf1z
    qmfc2 at, vf1
    jr ra
    mtc1 at, f0
}
