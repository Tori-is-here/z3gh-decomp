#include "m2c_prelude.h"

M2C_UNK func_00217620();
M2C_UNK func_00218540();
M2C_UNK or_shared_state_mask_group_b();

void func_00219E80(void *arg0)
{
    if (M2C_FIELD(arg0, s32 *, 0xC) != 0) {
        func_00218540(M2C_FIELD(arg0, s32 *, 0x10));
    } else {
        func_00218540(-1);
        or_shared_state_mask_group_b(-1);
        func_00217620(-1, 0x10);
    }
}
