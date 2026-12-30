#include "m2c_prelude.h"

M2C_UNK func_002BE5B0();

void func_002BE920(void *arg0)
{
    s16 temp_a1;
    temp_a1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s16 *, 0xB6);
    if (temp_a1 == -1) {
        return;
    }
    func_002BE5B0(arg0, temp_a1);
}
