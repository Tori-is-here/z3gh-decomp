#include "common.h"

void func_0017CB88(s32, s32 *, s32);
void func_001822A0();
extern s32 D_003DCCA4;
extern s32 D_003DCCB0;

void func_00182250(s32 arg0)
{
    func_001822A0();
    if (arg0 != 0) {
        func_0017CB88(arg0, &D_003DCCB0, 0x100);
        D_003DCCA4 = arg0 + 0x180;
    }
}
