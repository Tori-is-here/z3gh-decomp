#include "common.h"

extern u32 D_003C925C;

void func_00168030(u32 arg0)
{
    D_003C925C = arg0;
    if (arg0 >= 2U) {
        D_003C925C = 0;
    }
}
