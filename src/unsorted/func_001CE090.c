#include "m2c_prelude.h"

extern f32 D_00469C80[];
extern f32 D_00469C84[];
extern f32 D_00469C88[];
extern f32 D_00469C8C[];

s32 func_001CE090(u8 *arg0, u8 *arg1) {
    (*D_00469C80) = M2C_FIELD(M2C_FIELD(arg1, u8 **, 0x2C), f32 *, 0xC);
    (*D_00469C84) = M2C_FIELD(M2C_FIELD(arg1, u8 **, 0x2C), f32 *, 8);
    (*D_00469C88) = M2C_FIELD(M2C_FIELD(arg1, u8 **, 0x2C), f32 *, 4);
    (*D_00469C8C) = M2C_FIELD(M2C_FIELD(arg1, u8 **, 0x2C), f32 *, 0);
    return 1;
}
