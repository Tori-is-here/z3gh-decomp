#include "m2c_prelude.h"

extern void *D_004279D0;
extern void *D_004279D4;

s32 func_00218430(void) {
    s32 var_v0;

    var_v0 = 0;
    if ((M2C_FIELD(D_004279D4, s32 *, 0x1A0) != 0) || (M2C_FIELD(D_004279D4, s32 *, 0x1A4) != 0) || (M2C_FIELD(D_004279D0, s32 *, 0x8C) != 0) || (M2C_FIELD(D_004279D4, s32 *, 0x1A8) != 0)) {
        var_v0 = 1;
    }
    return var_v0;
}
