#include "common.h"

void func_00185D20();
extern s32 D_003DD260;

void func_00186050(void)
{
    if (D_003DD260 != 0) {
        D_003DD260 = 0;
        func_00185D20();
    }
}
