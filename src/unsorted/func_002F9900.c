#include "m2c_prelude.h"

M2C_UNK func_002F7460();
M2C_UNK func_002F8710();

void func_002F9900(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x30);
    func_002F8710(temp_s0);
    func_002F7460(temp_s0, 1);
}
