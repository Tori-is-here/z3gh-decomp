#include "m2c_prelude.h"

extern void **D_004284E8;

s32 func_002D3030(void) {
    return M2C_FIELD(*D_004284E8, s16 *, 0xCAE) == 0x1D;
}
