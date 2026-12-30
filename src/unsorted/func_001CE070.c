#include "m2c_prelude.h"

extern f32 D_00469C80[];

s32 func_001CE070(void *arg0, u8 *arg1) {
    (*D_00469C80) = *M2C_FIELD(arg1, f32 **, 0x2C);
    return 1;
}
