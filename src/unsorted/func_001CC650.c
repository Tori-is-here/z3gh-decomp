#include "m2c_prelude.h"

extern void func_001CC5F0();

s32 func_001CC650(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &func_001CC5F0;
    return 3;
}
