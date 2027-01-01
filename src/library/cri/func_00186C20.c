#include "common.h"

typedef struct Object {
    void *unknown_00;
    u8 pad_04[0x1BC];
    s32 unknown_1C0;
} Object;

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);
s32 func_00188A18(void *);
void func_00186E28(void *, s32, s32);

extern s32 D_0041D698;

void func_00186C20(Object *arg0, s32 arg1, s32 arg2)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041D698);
        return;
    }
    (*(void (**)(void *, s32))((u8 *)arg0->unknown_00 + 0x3C))(arg0, func_00188A18(arg0));
    func_00186E28(arg0, arg1, arg2);
    arg0->unknown_1C0 = 1;
}
