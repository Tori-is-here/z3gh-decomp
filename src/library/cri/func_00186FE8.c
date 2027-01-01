#include "common.h"

void func_00187058();
void func_00187078(s32, s32, s32 *);
void func_00187158(s32 *, s32, s32);
void func_00187250(s32);
extern s32 D_003DE8A0;
extern s32 D_0043CEC0;
extern s32 D_00440EC0;

void func_00186FE8(void)
{
    if (D_003DE8A0 != 0) {
        func_00187058();
        func_00187078(0, 0x4000, &D_00440EC0);
        func_00187250(8);
        func_00187158(&D_0043CEC0, 0x4000, 0);
        func_00187250(9);
        D_003DE8A0 = 0;
    }
}
