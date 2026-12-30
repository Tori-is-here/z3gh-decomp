#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0();

s32 func_00282B30(void *arg0, s32 arg1) {
    memcpy_001256A0(arg1, (u8 *)M2C_FIELD(arg0, s32 *, 0x30) + 0x6C, 0xC);
    return 1;
}
