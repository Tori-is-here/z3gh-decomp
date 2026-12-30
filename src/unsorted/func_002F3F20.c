#include "m2c_prelude.h"
M2C_UNK func_001F3610();
s32 func_002E9FE0();
M2C_UNK func_002EA000();
s32 func_002EA080();
M2C_UNK func_002EA0B0();
extern u8 *g_mode_reset_word_00428530;
void func_002F3F20(void)
{
    switch (func_002E9FE0()) {
    case 3:
        return;

    case 4:
        goto c4;

    case 0:
        func_002EA0B0();
        return;

    case 1:

    case 2:
        if (func_002EA080() == 1)
            goto x;
        return;

    default:
        return;
    }

    return;
c4:
    func_001F3610();

    M2C_FIELD(g_mode_reset_word_00428530, s32 *, 0x1C) = 0;
    return;
x:
    func_002EA000();
}
