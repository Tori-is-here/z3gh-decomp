#include "m2c_prelude.h"

extern M2C_UNK func_002B1A20[];
extern M2C_UNK D_004284B8;

s32 func_002B1A80(u8 *arg0, u8 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) *M2C_FIELD(arg1, s32 **, 0x2C);
    M2C_FIELD(arg0, f32 *, 0x2C) = *(f32 *)((u8 *)&D_004284B8 + *M2C_FIELD(arg0, s32 **, 0) * 4);
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &(*func_002B1A20);
    return 3;
}
