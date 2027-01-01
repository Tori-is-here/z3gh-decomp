#include "common.h"

void func_0018B740(const char *);
s32 func_00188190(void *);
s32 func_00187CA8(void *);
void func_0019AC60(s32, s32);

extern const char D_0041DD70[];

void func_00188C48(void *arg0, f32 arg1)
{
    s32 handle;
    f64 value;
    s32 whole;

    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041DD70);
        return;
    }
    handle = func_00187CA8(arg0);
    value = arg1 * 1000.0f + 0.5;
    whole = value;
    func_0019AC60(handle, whole > value ? whole - 1 : whole);
}
