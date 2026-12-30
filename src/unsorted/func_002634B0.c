#include "m2c_prelude.h"

M2C_UNK func_0020CB50();
s32 func_0020CC50();

s32 func_002634B0(u8 *arg0) {
    if ((M2C_FIELD(M2C_FIELD(arg0, u8 **, 0), s32 *, 0xC) != 3) && (func_0020CC50(M2C_FIELD(arg0, s8 *, 0x28)) != 0)) {
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        return 1;
    }
    func_0020CB50(M2C_FIELD(arg0, s8 *, 0x28));
    return 3;
}
