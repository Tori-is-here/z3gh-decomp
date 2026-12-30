#include "m2c_prelude.h"

extern u8 D_00560150[];

s32 func_002B4B10(s32 **arg0, u8 *arg1) {
    u8 *temp_a0;
    u8 *temp_t1;

    temp_t1 = M2C_FIELD(arg1, u8 **, 0x2C);
    temp_a0 = (M2C_FIELD(temp_t1, s32 *, 8) * 0x20E0) + (&(*D_00560150) + (**arg0 * 0x8380));
    M2C_FIELD(temp_a0, s32 *, 0x2098) = (s32) M2C_FIELD(temp_t1, s32 *, 4);
    M2C_FIELD(temp_a0, s32 *, 0x209C) = (s32) M2C_FIELD(temp_t1, s32 *, 0);
    return 1;
}
