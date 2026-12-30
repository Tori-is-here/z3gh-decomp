#include "m2c_prelude.h"

M2C_UNK func_0028DBD0();
extern M2C_UNK func_00294320[];
extern f32 D_00428434;

void func_00294240(u8 *arg0)
{
    f32 temp_f1;
    temp_f1 = D_00428434 - 0.05f;
    if ((D_00428434 = temp_f1) <= 0.0f) {
        D_00428434 = 0.0f;
        *((M2C_UNK **)(arg0 + 0x1C)) = (func_00294320 == 0) ? (0) : (func_00294320);
    } else {
        func_0028DBD0();
    }
}
