#include "m2c_prelude.h"

extern f32 D_004284C0;

s32 func_002B4B70(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (*M2C_FIELD(arg1, f32 **, 0x2C) * D_004284C0);
    return 1;
}
