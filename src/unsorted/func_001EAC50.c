#include "m2c_prelude.h"
extern s32 D_004281C8, D_004281CC;
extern u8 D_00469DB0[];
extern u8 *D_00469D30[32];
void func_001EAC50(void)
{
    s32 i;
    D_004281CC = 0;
    D_004281C8 = 0;
    for (i = 0; i < 32; i++) {
        D_00469D30[i] = &D_00469DB0[i * 64];
    }
}
