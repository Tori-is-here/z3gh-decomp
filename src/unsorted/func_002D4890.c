#include "m2c_prelude.h"

M2C_UNK func_002F5710();
M2C_UNK memset_00125858();
extern s32 D_004284E8;

void func_002D4890(void)
{
    if (D_004284E8 == 0) {
        return;
    }
    func_002F5710();
    memset_00125858(D_004284E8, 0, 0x40);
    D_004284E8 = 0;
}
