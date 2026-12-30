#include "m2c_prelude.h"

s32 func_00239810();

s32 func_001E9B40(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1FF8) < 2) {
        return 0;
    }
    return func_00239810();
}
