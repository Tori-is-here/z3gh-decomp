#include "m2c_prelude.h"

extern void *D_004284E8;

s32 func_002D2FF0(void) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(D_004284E8, void **, 0);
    if (M2C_FIELD(temp_a1, s16 *, 0xCAE) == 0x32) {
        M2C_FIELD(D_004284E8, s8 *, 0x30) = (s8) M2C_FIELD(temp_a1, s32 *, 0xBA4);
        return 1;
    }
    return 0;
}
