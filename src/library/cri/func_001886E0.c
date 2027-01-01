#include "common.h"

s32 func_00188190(void *);
void func_00186F08(void *);

void func_0018B740(s32 *, s32);
extern s32 D_0041DBB0;

void func_001886E0(void *arg0, s32 arg1)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740(&D_0041DBB0, arg1);
        return;
    }
    func_00186F08(arg0);
}
