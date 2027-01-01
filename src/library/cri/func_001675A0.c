#include "common.h"

extern void *volatile D_003C9250;
extern s32 D_003C9268[];

void func_00168F58(s32);

s32 *func_001675A0(void)
{
    D_003C9250;

    func_00168F58(0);
    return D_003C9268;
}
