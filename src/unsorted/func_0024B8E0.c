#include "m2c_prelude.h"

M2C_UNK func_00210170();
M2C_UNK func_0024D2A0();
M2C_UNK func_002575E0();
M2C_UNK func_00260860();
M2C_UNK func_002D2770();
M2C_UNK memset_00125858();
extern void *D_00427A5C;
extern u8 D_00542810[0x9B0];

void func_0024B8E0(void) {
    if (M2C_FIELD(D_00427A5C, s16 *, 0x916) != 0) {
        func_00210170();
        M2C_FIELD(D_00427A5C, s16 *, 0x916) = 0;
    }
    memset_00125858(D_00542810, 0, 0x9B0);
    func_0024D2A0();
    func_002575E0();
    func_00260860();
    func_002D2770();
}
