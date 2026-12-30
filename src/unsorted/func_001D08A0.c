#include "m2c_prelude.h"

extern void *D_00428160;

s32 func_001D08A0(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0x40) = (f32) M2C_FIELD(D_00428160, f32 *, 0x8930);
    return 1;
}
