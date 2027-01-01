#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
} Object;

void func_0016B0C0(s32);
s32 func_00188190();
void func_0018A550(void *);
void func_0018A5E0(void *, s32);
void func_0018A798(void *, s32, s32);
void func_0018B740(s32 *);
extern s32 D_0041E5C8;

void func_0018A858(Object *arg0, s32 arg1, s32 arg2)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041E5C8);
        return;
    }
    func_0016B0C0(arg0->unknown_4C);
    func_0018A798(arg0, arg1, arg2);
    func_0018A5E0(arg0, 1);
    func_0018A550(arg0);
}
