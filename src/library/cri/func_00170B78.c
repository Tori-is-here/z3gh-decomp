#include "common.h"

extern void *volatile D_003D8F78;
extern s32 D_003D8F7C;

void func_001672D0(void);

void func_00170B78(void)
{
    D_003D8F78;

    if (D_003D8F7C == 0)
        func_001672D0();
    D_003D8F7C++;
}
