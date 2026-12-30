#include "m2c_prelude.h"

extern u8 D_0051E750[];

void func_002116B0(s32 arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    void *temp_a0;

    temp_a0 = D_0051E750 + (arg0 * 0x2140);
    M2C_FIELD(temp_a0, f32 *, 0x2138) = fparg0;
    M2C_FIELD(temp_a0, f32 *, 0x10) = fparg1;
    M2C_FIELD(temp_a0, f32 *, 0x14) = fparg2;
    M2C_FIELD(temp_a0, f32 *, 0x18) = fparg3;
    M2C_FIELD(temp_a0, s32 *, 0x1C) = 0x3F800000;
}
