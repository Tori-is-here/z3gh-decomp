#include "m2c_prelude.h"

extern void *D_004279D0;

s32 func_0020FCE0(void) {
    s32 temp = M2C_FIELD(D_004279D0, s32 *, 0x78);
    M2C_FIELD(D_004279D0, s32 *, 0x78) = temp + 1;
    if (M2C_FIELD(D_004279D0, s32 *, 0x78) >= 8) {
        M2C_FIELD(D_004279D0, s32 *, 0x78) = 0;
    }
    return temp;
}
