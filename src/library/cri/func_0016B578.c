#include "common.h"

extern void (*D_003CA648)(s32, s32);
extern s32 D_003CA64C;
extern s32 D_003CA650;

void func_0016B578(void)
{
    if (D_003CA648 != NULL)
        D_003CA648(D_003CA64C, D_003CA650);
}
