#include "common.h"

void func_00176C48(s32, s32);
void func_00177168(s32);
void func_001772D0(s32, s32);
s32 func_0017C8D0();

void func_00177100(s32 arg0, s32 arg1)
{
    if (func_0017C8D0() != 0) {
        func_00176C48(0, 0xFF03020C);
        return;
    }
    func_001772D0(arg0, arg1);
    func_00177168(arg0);
}
