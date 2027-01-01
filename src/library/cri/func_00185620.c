#include "common.h"

typedef struct Object Object;

s32 func_00188190(Object *);
s32 func_0018B740(const char *, ...);
s32 func_00187CA8(Object *);
void func_00199158(s32, u8 **, s32 *);

extern const char D_0041D1B0[];

void func_00185620(Object *arg0, u8 **arg1, s32 *arg2)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041D1B0);
        *arg1 = NULL;
        *arg2 = 0;
        return;
    }
    func_00199158(func_00187CA8(arg0), arg1, arg2);
    if (*arg2 >= 4) {
        *arg2 -= 4;
        *arg1 += 4;
    }
}
