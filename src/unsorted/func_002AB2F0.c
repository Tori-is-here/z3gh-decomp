#include "m2c_prelude.h"

s32 func_002A7470();

s32 func_002AB2F0(u8 *arg0) {
    if (func_002A7470() == 0) {
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        return 1;
    }
    return 3;
}
