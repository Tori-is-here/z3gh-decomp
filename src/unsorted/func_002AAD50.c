#include "m2c_prelude.h"

M2C_UNK func_002AAC60();
M2C_UNK func_002B7200();

void func_002AAD50(void *arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 0) = (s32) M2C_FIELD(M2C_FIELD(arg1, void **, 0x2C), s32 *, 4);
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    func_002B7200((u8 *) arg0 + 0x1C);
    M2C_FIELD(arg0, M2C_UNK (**)(void *, void *), 0x10) = func_002AAC60;
    func_002AAC60(arg0, arg1);
}
