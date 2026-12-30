#include "m2c_prelude.h"

s32 func_00289170();
M2C_UNK func_002891A0();
extern void func_00275DE0();

void func_00275D10(void *arg0) {
    void *var_v0;

    if (func_00289170() == 8) {
        var_v0 = (void *)&func_00275DE0;
        M2C_FIELD(arg0, void **, 0x1C) = var_v0 == 0 ? 0 : var_v0;
        func_002891A0();
    }
}
