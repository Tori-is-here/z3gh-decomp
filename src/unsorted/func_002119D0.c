#include "m2c_prelude.h"

extern void *D_004279D0;

s32 func_002119D0(void) {
    s32 value = M2C_FIELD(D_004279D0, s32 *, 0x74);
    M2C_FIELD(D_004279D0, s32 *, 0x74) = value + 1;
    if (M2C_FIELD(D_004279D0, s32 *, 0x74) >= 0x10) {
        M2C_FIELD(D_004279D0, s32 *, 0x74) = 0;
    }
    return value;
}
