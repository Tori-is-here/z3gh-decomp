#include "common.h"

void func_00186850(s32, s32, s32, s32);
s32 func_00188190();
void func_0018B740(s32 *);
extern s32 D_0041D530;
extern s32 D_0041D560;

void func_001867C8(s32 arg0, s32 arg1)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041D530);
        return;
    }
    if (arg1 == 0) {
        func_0018B740(&D_0041D560);
        return;
    }
    func_00186850(arg0, arg1, 0, -1);
}
