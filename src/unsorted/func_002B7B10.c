#include "m2c_prelude.h"

extern void func_002B7AF0();

s32 func_002B7B10(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x14) = &func_002B7AF0;
    return 1;
}
