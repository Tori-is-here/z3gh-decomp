#include "common.h"

s32 func_00188190();
void func_0018B740(s32 *);
s32 func_0018C380(s32);
extern s32 D_0041E820;

s32 func_0018C398(s32 arg0)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041E820);
        return 0;
    }
    return func_0018C380(arg0) != 1;
}
