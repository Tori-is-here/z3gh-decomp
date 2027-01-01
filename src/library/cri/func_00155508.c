#include "common.h"

void *memset(void *, s32, u32);

extern s32 D_003B8800;
extern s32 D_003B8804;
extern s32 D_003B8808;

void func_00155508(void)
{
    memset(&D_003B8808, 0, 0x100U);
    D_003B8800 = 0;
    D_003B8804 = 0;
}
