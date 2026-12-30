#include "m2c_prelude.h"

extern f32 D_00469CA8[];

s32 func_001CF8E0(void *arg0, u8 *arg1) {
    (*D_00469CA8) = *M2C_FIELD(arg1, f32 **, 0x2C);
    return 1;
}
