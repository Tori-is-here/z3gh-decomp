#include "m2c_prelude.h"

extern s8 D_00560150[];

s32 func_002B3B40(s32 **arg0, u8 *arg1) {
    u8 *temp_a2;

    temp_a2 = M2C_FIELD(arg1, u8 **, 0x2C);
    M2C_FIELD(((M2C_FIELD(temp_a2, s32 *, 4) * 0x20E0) + (&(*D_00560150) + (**arg0 * 0x8380))), f32 *, 0x2094) = (f32) M2C_FIELD(temp_a2, f32 *, 0);
    return 1;
}
