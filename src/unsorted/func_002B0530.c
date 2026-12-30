#include "m2c_prelude.h"

M2C_UNK func_002A7C00();
M2C_UNK func_002B0830();
M2C_UNK memset_00125858();
extern s32 D_00427CB0;
extern s32 D_00427CB4;
extern s32 D_00427CB8;
extern s32 D_00427CBC;
extern s32 D_00428480;
extern s8 D_00428484;
extern s32 D_00428488;
extern M2C_UNK D_0055FFA0[];
extern s8 D_00560130[];

extern s32 D_004284A8;
extern s32 D_004284A4;
void func_002B0530(void)
{
    s8 *var_s2;
    s32 var_s0_2;
    s8 *var_s1;
    D_00428480 = 0;
    var_s0_2 = 0;
    do {
        func_002B0830(var_s0_2);
        var_s0_2 += 1;
    } while (var_s0_2 < 2);
    func_002A7C00();
    D_00428484 = 0;
    D_00427CB0 = -1;
    var_s0_2 = 0;
    D_00427CB4 = -1;
    var_s2 = D_0055FFA0;
    D_00427CB8 = -1;
    var_s1 = D_00560130;
    D_00427CBC = -1;
    D_00428488 = 0;
    do {
        memset_00125858(var_s2, 0, 0x10);
        var_s0_2 += 1;
        *var_s1 = 0;
        var_s2 += 0x10;
        var_s1 += 1;
    } while (var_s0_2 < 0x19);
    D_004284A4 = 0;
    D_004284A8 = 0;
}
