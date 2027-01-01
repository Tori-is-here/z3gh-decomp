#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    void *unknown_4C;
    u8 pad_50[0x168];
    s32 unknown_1B8;
} Object;

s32 func_00188190(Object *);
s32 func_0018B740(const char *, ...);
s32 func_001572C0(void *, s32, s32, s32 *, s32 *, s32 *);
s32 func_00157418(void *);
void func_0016AE80(void *, s32, s32, s32, s32);

extern const char D_0041E560[];
extern const char D_0041E590[];

void func_0018A798(Object *arg0, void *arg1, s32 arg2)
{
    s32 first;
    s32 second;
    s32 third;
    void *handle;

    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041E560);
        return;
    }
    handle = arg0->unknown_4C;
    if (func_001572C0(arg1, arg2, arg0->unknown_1B8, &first, &second, &third) == 0)
        func_0016AE80(handle, func_00157418(arg1), first, second, third);
    else
        func_0018B740(D_0041E590, arg1, arg2);
}
