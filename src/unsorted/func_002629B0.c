#include "m2c_prelude.h"

M2C_UNK func_00211380();

s32 func_002629B0(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg1, void **, 0x2C);
    func_00211380(M2C_FIELD(temp_v0, s32 *, 4), M2C_FIELD(temp_v0, s32 *, 0));
    return 1;
}
