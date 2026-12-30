#include "m2c_prelude.h"

extern void **D_004284E8;

s32 func_002D2DA0(void) {
    return M2C_FIELD(*D_004284E8, s16 *, 0xCAE) == 0x1B;
}
