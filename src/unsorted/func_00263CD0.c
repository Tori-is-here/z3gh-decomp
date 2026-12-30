#include "m2c_prelude.h"

extern s32 D_00428340;

s32 func_00263CD0(void *arg0, void *arg1) {
    D_00428340 = *M2C_FIELD(arg1, s32 **, 0x2C);
    return 1;
}
