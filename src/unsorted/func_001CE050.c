#include "m2c_prelude.h"

extern f32 D_00469C84[];

s32 func_001CE050(void *arg0, u8 *arg1) {
    (*D_00469C84) = *M2C_FIELD(arg1, f32 **, 0x2C);
    return 1;
}
