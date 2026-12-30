#include "m2c_prelude.h"

extern void *D_00427A04;

s16 func_00229CD0(void) {
    if (M2C_FIELD(D_00427A04, s32 *, 0x10B0) & 1) {
        return -1;
    }
    return M2C_FIELD(D_00427A04, s16 *, 0x10C4);
}
