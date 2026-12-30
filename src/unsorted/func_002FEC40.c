#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0();

void func_002FEC40(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        memcpy_001256A0(arg1, (u8 *)M2C_FIELD(arg0, s32 *, 0x30) + 0x50, 0x10);
    }
}
