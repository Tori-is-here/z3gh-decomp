#include "m2c_prelude.h"

M2C_UNK func_00145040();
void func_00145200(s32 arg0, s32 arg1, f32 arg2);
M2C_UNK func_0028DFB0();
extern M2C_UNK func_002941B0[];
extern M2C_UNK func_002941C0[];
extern s32 D_004283F0;
extern M2C_UNK *D_00428444;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern f32 D_004960D0[];

void func_002927F0(u8 *arg0)
{
    s32 temp_v1;
    temp_v1 = D_004283F0 - 1;
    D_004283F0 = temp_v1;
    if (temp_v1 != 0 && !((*D_0058664E | *D_00586706) & 0x4000)) {
        return;
    }
    func_00145200(0, 0, *D_004960D0);
    if (!(*D_004960D0 <= 0.0f)) {
        func_00145040(0, 0, 3, 0);
    }
    func_0028DFB0(-1);
    *((M2C_UNK **)(arg0 + 0x1C)) = (func_002941C0 == 0) ? (0) : (func_002941C0);
    D_00428444 = func_002941B0;
}
