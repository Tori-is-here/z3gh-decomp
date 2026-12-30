#include "m2c_prelude.h"

extern M2C_UNK func_001D0910[];

s32 func_001D0960(u8 *arg0, u8 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) *M2C_FIELD(arg1, s32 **, 0x2C);
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &(*func_001D0910);
    return 3;
}
