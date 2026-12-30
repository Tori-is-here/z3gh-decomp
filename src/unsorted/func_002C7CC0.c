#include "m2c_prelude.h"

M2C_UNK func_0020BB50();
M2C_UNK func_00248290();
M2C_UNK func_002D2770();
M2C_UNK memset_00125858();
extern M2C_UNK *D_004279D0;
extern u8 D_00571670[0x2E0];

void func_002C7CC0(void) {
    memset_00125858(D_004279D0, 0, 0xA0);
    func_00248290();
    func_002D2770();
    func_0020BB50(0x400008, 1);
    func_0020BB50(0x400010, 1);
    func_0020BB50(0x400020, 1);
    func_0020BB50(0x400040, 1);
    func_0020BB50(0x400080, 1);
    memset_00125858(&D_00571670, 0, 0x2E0);
}
