#include "m2c_prelude.h"

extern s32 D_00427FA8;

s32 func_002B3350(void *arg0) {
    if (D_00427FA8 != 0) {
        M2C_FIELD(arg0, s32 (**)(void *), 0x10) = func_002B3350;
        return 3;
    }
    M2C_FIELD(arg0, s32 (**)(void *), 0x10) = NULL;
    return 1;
}
