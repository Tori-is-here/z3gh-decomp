#include "m2c_prelude.h"

M2C_UNK func_002A4B30();
M2C_UNK release_pool_block();

void func_002BE950(u8 *arg0)
{
    s32 *temp_s0;
    s32 temp_a0;
    if (arg0 != NULL) {
        temp_s0 = M2C_FIELD(arg0, s32 **, 0x30);
        temp_a0 = *temp_s0;
        if (temp_a0 != 0) {
            func_002A4B30(temp_a0);
        }
        release_pool_block(temp_s0);
    }
}
