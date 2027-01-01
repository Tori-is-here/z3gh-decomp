#include "common.h"

typedef struct Hooks {
    u8 pad_00[0x28];
    s32 (*unknown_28)(s32, s32);
} Hooks;

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
} Object;

s32 func_0018B430(void *);
Hooks *func_0018B410(void);

void func_0018B0C8(Object *arg0, s32 arg1)
{
    Hooks *hooks;
    s32 handle;

    if (func_0018B430(arg0) != 1)
        return;
    hooks = func_0018B410();
    handle = arg0->unknown_14;
    if (hooks != NULL && hooks->unknown_28 != NULL)
        hooks->unknown_28(handle, arg1);
}
