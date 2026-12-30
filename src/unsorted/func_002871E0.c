#include "m2c_prelude.h"

M2C_UNK func_002866E0();
extern f32 D_0042803C;

void func_002871E0(void *arg0)
{
    f32 temp_f1;
    void *temp_s0;
    temp_s0 = M2C_FIELD(arg0, void **, 0x30);
    func_002866E0(temp_s0);
    temp_f1 = M2C_FIELD(temp_s0, f32 *, 0xC) - D_0042803C;
    M2C_FIELD(temp_s0, f32 *, 0xC) = temp_f1;
    if (temp_f1 > 0.0f) {
        return;
    }
    M2C_FIELD(temp_s0, s8 *, 2) = 5;
    M2C_FIELD(temp_s0, s8 *, 3) = 1;
}
