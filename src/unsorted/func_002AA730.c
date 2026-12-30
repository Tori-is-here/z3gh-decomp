#include "m2c_prelude.h"

M2C_UNK func_002AA690();
M2C_UNK func_002B7200();

void func_002AA730(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    func_002B7200((u8 *)arg0 + 0x1C);
    M2C_FIELD(arg0, M2C_UNK (**)(void *, s32), 0x10) = func_002AA690;
    func_002AA690(arg0, arg1);
}
