#include "common.h"

void func_001A4A88(void);
void func_001A3740(void);
void func_001A48B8(void);
void func_00171F60(void);

extern s32 D_003DEC18;

void func_001A40B8(void)
{
    if (D_003DEC18 > 0) {
        func_001A4A88();
        func_001A3740();
        func_001A48B8();
        func_00171F60();
        D_003DEC18 -= 1;
    }
}
