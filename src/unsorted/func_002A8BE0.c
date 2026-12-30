#include "m2c_prelude.h"

M2C_UNK func_002A0DF0();
M2C_UNK func_002ACD90();
extern void *D_00428480;

void func_002A8BE0(void)
{
    void *temp_s0;
    temp_s0 = D_00428480;
    if (((void *)M2C_FIELD(temp_s0, s32 *, 8)) != 0) {
        func_002ACD90();
    }
    if (M2C_FIELD(temp_s0, s32 *, 0x124) >= 0) {
        func_002A0DF0();
    }
}
