#include "m2c_prelude.h"
s32 func_0031F950(s32, s32, void *, s32, s32);
extern M2C_UNK D_00422EF0[];
extern s32 D_004285F8, D_004285FC, D_004283EC, D_00428428, D_00428448;
extern void func_00291D70();
extern void func_00292280();
void func_00292340(u8 *arg0)
{
    M2C_UNK *p;
    switch (D_004285F8) {
    case 2: goto check;
    case 3:
        if (D_004285FC < -10) {
            p = (&func_00291D70 == 0) ? 0 : &func_00291D70;
            *(M2C_UNK **)(arg0 + 0x1C) = p;
            D_00428448 = 0;
            return;
        }
        break;
    default: return;
    }
check:
    if (func_0031F950(D_004283EC, 0, D_00422EF0, D_00428428, 0x3C4)) {
        p = (&func_00291D70 == 0) ? 0 : &func_00291D70;
        *(M2C_UNK **)(arg0 + 0x1C) = p;
        D_00428448 = 0;
    } else {
        p = (&func_00292280 == 0) ? 0 : &func_00292280;
        *(M2C_UNK **)(arg0 + 0x1C) = p;
    }
}
