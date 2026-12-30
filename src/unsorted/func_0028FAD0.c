#include "m2c_prelude.h"
s32 func_0031F500(s32, s32, void *, void *, s32);
void func_0028DFB0(s32);
extern void func_00294200();
extern M2C_UNK D_00422F50[];
extern s32 D_004285F8;
extern s32 D_004285FC;
extern s32 D_004283EC;
extern M2C_UNK *D_00428444;
extern M2C_UNK D_00586584[];
extern M2C_UNK D_0055EA80[];
extern void func_0028F600();
extern void func_0028F860();

void func_0028FAD0(u8 *arg0)
{
    void (*var_v1)();
    void (*var_v1_2)();
    void (*var_v1_3)();
    void (*var_v1_4)();
    switch (D_004285F8) {
    case 2:
        break;

    case 3:
        D_004285FC = -5;
        break;

    default:
        return;
    }

    switch (D_004285FC) {
    case 0:

    case -1:

    case -2:
        if (*((s32 *)(((u8 *)D_00586584) + (D_004283EC << 6))) != 0) {
            if (func_0031F500(D_004283EC, 0, D_00422F50, D_0055EA80, 6) != 0) {
                func_0028DFB0(4);
                var_v1 = &func_00294200;
                var_v1 = (var_v1 == 0) ? (0) : (var_v1);
                *((void (**)())(arg0 + 0x1C)) = var_v1;
                D_00428444 = &func_0028F600;
                break;
            }
            var_v1_2 = (&func_0028F860 == 0) ? (0) : (&func_0028F860);
            *((void (**)())(arg0 + 0x1C)) = var_v1_2;
            break;
        }
        func_0028DFB0(0x19);
        var_v1_3 = &func_00294200;
        var_v1_3 = (var_v1_3 == 0) ? (0) : (var_v1_3);
        *((void (**)())(arg0 + 0x1C)) = var_v1_3;
        D_00428444 = &func_0028F600;
        break;

    case -5:

    default:
        func_0028DFB0(4);
        var_v1_4 = &func_00294200;
        var_v1_4 = (var_v1_4 == 0) ? (0) : (var_v1_4);
        *((void (**)())(arg0 + 0x1C)) = var_v1_4;
        D_00428444 = &func_0028F600;
    }
}
