#include "m2c_prelude.h"

extern s32 D_00427D24;

void func_002C6EE0(s32 arg0) {
    s32 temp_v1;

    if (arg0 != 0) {
        temp_v1 = D_00427D24 + 0x10;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(arg0)
            sqc2 vf1, 0(temp_v1)
        }
    }
}
