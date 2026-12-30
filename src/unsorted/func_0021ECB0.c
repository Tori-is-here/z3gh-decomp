#include "m2c_prelude.h"

M2C_UNK func_0021F000();
M2C_UNK memset_00125858();
extern s32 D_00427A04;

void func_0021ECB0(void) {
    s32 temp_s0;

    temp_s0 = D_00427A04;
    func_0021F000();
    memset_00125858(temp_s0, 0, 0x1180);
}
