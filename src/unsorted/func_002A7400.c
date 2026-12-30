#include "m2c_prelude.h"

extern u8 *D_0042847C;

void func_002A7400(s32 arg0, s32 arg1, s32 arg2) {
    *(s32 *)(*(s32 *)(M2C_FIELD(D_0042847C, s32 *, 0x48) + (arg0 * 4)) + (arg1 * 0xE0)) = arg2;
}
