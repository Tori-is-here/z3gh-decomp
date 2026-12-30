#include "m2c_prelude.h"

extern void *D_00428160;

s32 func_001D0880(void *arg0, void *arg1) {
    M2C_FIELD(D_00428160, s8 *, 0x8AEE) = (s8) *M2C_FIELD(arg1, s32 **, 0x2C);
    return 1;
}
