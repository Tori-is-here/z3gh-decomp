#include "m2c_prelude.h"

extern void *D_00428480;

s32 func_002B04E0(void) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(D_00428480, s32 *, 0x10) == 1) {
        var_v0 = 1;
    }
    return var_v0;
}
