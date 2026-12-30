#include "m2c_prelude.h"

s32 func_002B1990(void *arg0, void *arg1) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg1, void **, 0x38);
    M2C_FIELD(temp_v1, s32 *, 0x68) = 0;
    M2C_FIELD(temp_v1, s32 *, 0x6C) = 0;
    return 1;
}
