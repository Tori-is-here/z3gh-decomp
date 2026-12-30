#include "m2c_prelude.h"

extern u8 *D_0042847C;

void func_002A6F00(s32 arg0, s32 arg1, f32 fparg0) {
    u8 *temp_a0;

    temp_a0 = (unsigned char *) (*(s32 *)(M2C_FIELD(D_0042847C, s32 *, 0x50) + (arg0 * 4)) + (arg1 * 0x2C));
    if (M2C_FIELD(temp_a0, s32 *, 4) >= 0) {
        M2C_FIELD(temp_a0, f32 *, 0x20) = fparg0;
    }
    if (M2C_FIELD(temp_a0, s32 *, 0) >= 0) {
        M2C_FIELD(temp_a0, f32 *, 0x20) = fparg0;
    }
}
