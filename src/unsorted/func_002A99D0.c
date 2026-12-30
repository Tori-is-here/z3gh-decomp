#include "m2c_prelude.h"

extern s32 D_00427CB0;

s32 func_002A99D0(void *arg0, void *arg1) {
    D_00427CB0 = *M2C_FIELD(arg1, s32 **, 0x2C);
    return 1;
}
