#include "m2c_prelude.h"

M2C_UNK func_001AD8A0();
M2C_UNK memcpy_001256A0();
extern s32 D_00428160;
extern s32 D_004281C8;
extern void *D_004281CC;
extern void *D_00469D30[];

void func_001EAB80(void *arg0)
{
    s8 *new_var;
    s8 temp_a0;
    void *temp_s0;
    if (*((s32 *)(((s8 *)arg0) + 0x38)) & 1) {
        temp_a0 = *(((s8 *)arg0) + 0x35);
        new_var = arg0;
        if (temp_a0 >= 0 && temp_a0 < 4) {
            *(((s8 *)(D_00428160 + temp_a0 * 0x2030)) + 0x2836) = 0;
            func_001AD8A0(D_00428160 + *(new_var + 0x35) * 0x2030 + 0x1B90);
        }
    }
    if (D_004281C8 >= 0x20) {
        return;
    }
    temp_s0 = D_00469D30[D_004281C8];
    D_004281C8 += 1;
    memcpy_001256A0(temp_s0, arg0, 0x40);
    *((void **)(((s8 *)temp_s0) + 0x3C)) = D_004281CC;
    D_004281CC = temp_s0;
}
