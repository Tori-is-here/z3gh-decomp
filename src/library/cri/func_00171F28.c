#include "common.h"

extern s32 D_0041C618[];
extern s32 *volatile D_00439480;

s32 *func_00171F68(void);
void func_00171F78(s32);

void func_00171F28(void)
{
    D_00439480 = D_0041C618;

    *func_00171F68() = 0;
    func_00171F78(0x80);
}
