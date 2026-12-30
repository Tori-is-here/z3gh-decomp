#include "m2c_prelude.h"

M2C_UNK retire_tcb_records_by_masks();
extern s32 D_004284E8;

void func_002D49B0(void)
{
    if (D_004284E8 == 0) {
        return;
    }
    retire_tcb_records_by_masks(0x20, 0x400000, 0);
}
