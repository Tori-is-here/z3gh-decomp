#include "common.h"

typedef struct Object Object;

s32 func_00188190(Object *);
s32 func_0018B740(const char *, ...);
void func_00188088(Object *, s32, s32);

extern char D_0041D9E0[];

void func_001881C0(Object *arg0, s32 arg1)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041D9E0);
        return;
    }
    func_00188088(arg0, 0x36, arg1 * 1000);
}
