#include "m2c_prelude.h"

M2C_UNK func_002C5530();
M2C_UNK func_002C7BD0();
M2C_UNK retire_tcb_record();
extern void *D_00428540;

void func_002F6F40(void)
{
    s32 pad[12];
    if (D_00428540 != 0) {
        retire_tcb_record(D_00428540);
        D_00428540 = 0;
    }
    func_002C5530();
    pad[5] = 1;
    pad[4] = 2;
    func_002C7BD0(&pad[0]);
}
