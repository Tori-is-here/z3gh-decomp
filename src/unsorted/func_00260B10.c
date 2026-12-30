#include "m2c_prelude.h"

M2C_UNK func_00210170();
extern void *D_00427A5C;

s32 func_00260B10(void) {
    if (M2C_FIELD(D_00427A5C, s16 *, 0x916) != 0) {
        func_00210170();
        M2C_FIELD(D_00427A5C, s16 *, 0x916) = 0;
    }
    return 1;
}
