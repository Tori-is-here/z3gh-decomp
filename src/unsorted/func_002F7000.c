#include "m2c_prelude.h"

M2C_UNK func_001F8AE0();

void func_002F7000(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x10);
    if (M2C_FIELD(temp_a0, s32 *, 0x10) != 0) {
        func_001F8AE0(temp_a0);
    }
}
