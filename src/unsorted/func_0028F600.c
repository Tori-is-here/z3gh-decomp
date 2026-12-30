#include "m2c_prelude.h"

M2C_UNK func_00145040();
M2C_UNK func_00145200(M2C_UNK a, float b, M2C_UNK c);
M2C_UNK func_0028DFB0();
extern M2C_UNK func_002941B0[];
extern M2C_UNK func_002941C0[];
extern s32 D_004283F8;
extern u8 *D_0042843C;
extern M2C_UNK *D_00428444;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern f32 D_004960D0[];

void func_0028F600(void)
{
    s8 *new_var;
    if ((*D_0058664E | *D_00586706) & 0x4000) {
        func_00145200(0, *D_004960D0, 0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 3, 0);
        }
        D_004283F8 = 2;
        func_0028DFB0(-1);
        new_var = (s8 *)D_0042843C;
        *((M2C_UNK **)(new_var + 0x1C)) =
            (((M2C_UNK *)(&(*func_002941C0))) == 0) ? (0) : ((M2C_UNK *)(&(*func_002941C0)));
        D_00428444 = &(*func_002941B0);
    }
}
