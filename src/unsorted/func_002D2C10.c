#include "m2c_prelude.h"

extern void **D_004284E8;

u16 func_002D2C10(void) {
    s32 var_v0;

    if (M2C_FIELD(*D_004284E8, s16 *, 0xCAE) == 0x31) {
        return 2;
    }
    return 0;
}
