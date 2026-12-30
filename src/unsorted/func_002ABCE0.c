#include "m2c_prelude.h"

extern void func_002ABBE0();

s32 func_002ABCE0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0x42080000;
    M2C_FIELD(arg0, s32 *, 0x38) = 0x3FE1E1E2;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &func_002ABBE0;
    return 3;
}
