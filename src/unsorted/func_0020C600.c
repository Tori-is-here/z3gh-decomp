#include "m2c_prelude.h"

extern s32 D_00428258;
extern s32 D_004DBF00[];

s32 func_0020C600(void) {
    s32 temp_v0;

    temp_v0 = D_004DBF00[D_00428258];
    D_00428258 += 1;
    if (D_00428258 >= 0x800) {
        D_00428258 = 0;
    }
    return temp_v0;
}
