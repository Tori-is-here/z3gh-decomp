#include "m2c_prelude.h"

M2C_UNK memset_00125858();
extern M2C_UNK D_00428338;
extern u8 D_00543260[0x10];
extern u8 D_00543270[0x18];

void func_0025EB50(void) {
    memset_00125858(D_00543270, 0, 0x18);
    memset_00125858(D_00543260, 0, 0x10);
    memset_00125858(&D_00428338, 0, 8);
}
