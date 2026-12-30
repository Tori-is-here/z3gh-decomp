#include "m2c_prelude.h"

M2C_UNK func_0020BB50();
M2C_UNK retire_tcb_records_by_masks();
extern void *D_00427A58;

void func_00248400(void) {
    retire_tcb_records_by_masks(0x400, 0x20000, 0);
    func_0020BB50(0x400008, 1);
    func_0020BB50(0x400010, 1);
    func_0020BB50(0x400020, 1);
    func_0020BB50(0x400040, 1);
    func_0020BB50(0x400080, 1);
    M2C_FIELD(D_00427A58, s16 *, 0x3D0) = 0;
}
