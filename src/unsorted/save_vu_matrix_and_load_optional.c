#include "m2c_prelude.h"

asm void save_vu_matrix_and_load_optional(const void *matrix)
{
    vmove.xyzw vf24, vf28
    vmove.xyzw vf25, vf29
    bnez a0, load
    vmove.xyzw vf26, vf30
    jr ra
    vmove.xyzw vf27, vf31
load:
    vmove.xyzw vf27, vf31
    lqc2 vf28, 0(a0)
    lqc2 vf29, 0x10(a0)
    lqc2 vf30, 0x20(a0)
    jr ra
    lqc2 vf31, 0x30(a0)
}
