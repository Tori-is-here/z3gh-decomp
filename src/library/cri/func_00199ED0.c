#include "common.h"

void func_00107AF0();
void func_0017CC98(s32 *, s32, s32);
extern s32 D_003DEB18;
extern s32 D_0044A9F8;

void func_00199ED0(void)
{
    if (D_003DEB18 != 0) {
        func_00107AF0();
        func_0017CC98(&D_0044A9F8, 0, 0x48);
    }
}
