#include "m2c_prelude.h"

M2C_UNK func_00210410();

s32 func_00260CD0(void *arg0, void *arg1) {
    f32 sp20[4];

    func_00210410(*M2C_FIELD(arg1, s32 **, 0x2C), sp20);
    M2C_FIELD(arg1, f32 *, 0x40) = sp20[0];
    return 1;
}
