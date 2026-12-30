#include "m2c_prelude.h"

extern void *D_00543450[], *D_00543490[], *D_005434D0[];
void func_00263D90(void *first, void *second, void *third, s32 index)
{
    if (first != 0)
        D_00543450[index] = first;
    if (second != 0)
        D_00543490[index] = second;
    if ((s32)third != 0)
        D_005434D0[index] = third;
}
