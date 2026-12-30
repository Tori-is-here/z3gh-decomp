#include "m2c_prelude.h"

M2C_UNK func_00145040();

s32 func_002B3680(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg1, void **, 0x2C);
    func_00145040(M2C_FIELD(temp_v0, s32 *, 8), M2C_FIELD(temp_v0, s32 *, 4), M2C_FIELD(temp_v0, s32 *, 0), 0);
    return 1;
}
