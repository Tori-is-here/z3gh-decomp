#include "m2c_prelude.h"

M2C_UNK func_00218540();
M2C_UNK retire_tcb_records_by_masks();

void func_0021A700(void) {
    retire_tcb_records_by_masks(0x400, 0x40000, 0);
    func_00218540(-1);
}
