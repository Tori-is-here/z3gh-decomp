#include "m2c_prelude.h"

M2C_UNK func_002EBAA0();
extern f32 D_0042803C;

void func_002EBE50(void *arg0)
{
    f32 temp_f1;
    void *temp_s0;
    temp_s0 = M2C_FIELD(arg0, void **, 0x30);
    func_002EBAA0(temp_s0);
    temp_f1 = M2C_FIELD(temp_s0, f32 *, 8) - D_0042803C;
    M2C_FIELD(temp_s0, f32 *, 8) = temp_f1;
    if (temp_f1 > 0.0f) {
        return;
    }
    M2C_FIELD(temp_s0, s8 *, 1) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
}
