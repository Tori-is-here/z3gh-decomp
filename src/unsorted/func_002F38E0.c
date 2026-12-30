#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();

void func_002F38E0(u8 *arg0)
{
    u8 *temp_a0;
    temp_a0 = (u8 *)M2C_FIELD(arg0, s32 *, 0x30);
    if (temp_a0 != 0) {
        retire_tcb_record(temp_a0);
    }
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}
