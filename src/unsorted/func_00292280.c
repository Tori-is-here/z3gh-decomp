#include "m2c_prelude.h"
s32 func_0031F950(s32, s32, void *, s32, s32);
extern M2C_UNK D_00422ED0[];
extern s32 D_004285F8, D_004283EC, D_0042842C, D_00428448;
extern void func_00291D70();
extern void func_002920E0();
void func_00292280(u8 *arg0)
{
    M2C_UNK *p;
    switch (D_004285F8) {
    case 2: goto two;
    case 3:
        p = (&func_00291D70 == 0) ? 0 : &func_00291D70;
        *(M2C_UNK **)(arg0 + 0x1C) = p;
        D_00428448 = 0;
        break;
    default: return;
    two:
        if (func_0031F950(D_004283EC, 0, D_00422ED0, D_0042842C, 0xBA80)) {
            p = (&func_00291D70 == 0) ? 0 : &func_00291D70;
            *(M2C_UNK **)(arg0 + 0x1C) = p;
            D_00428448 = 0;
        } else {
            p = (&func_002920E0 == 0) ? 0 : &func_002920E0;
            *(M2C_UNK **)(arg0 + 0x1C) = p;
        }
        break;
    }
done:
    return;
}
