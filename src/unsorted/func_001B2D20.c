#include "m2c_prelude.h"

extern u8 *D_00428160;

s32 func_001B2D20(void) {
    if (D_00428160 == NULL) {
        return -2;
    }
    if (M2C_FIELD(D_00428160, s8 *, 0x8AEC) != 0) {
        return M2C_FIELD(D_00428160, s32 *, 0x8938);
    }
    return -1;
}
