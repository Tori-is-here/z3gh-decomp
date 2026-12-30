#include "m2c_prelude.h"

M2C_UNK release_pool_block();
extern s32 D_00428508;

void func_002E9FB0(void)
{
    if (D_00428508 == 0) {
        return;
    }
    release_pool_block(D_00428508);
    D_00428508 = 0;
}
