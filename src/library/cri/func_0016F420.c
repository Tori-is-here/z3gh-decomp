#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    u8 pad_10[0xC];
    void (*unknown_1C)(void *, s32);
    void *unknown_20;
} Object;

void func_0016EF58(void);
void func_0016EF70(void);

s32 func_0016F420(Object *arg0, s32 arg1, s32 arg2, s32 *arg3)
{
    s32 size;

    func_0016EF58();
    if (arg1 == 0) {
        size = 0;
    } else if (arg1 == 1) {
        size = arg0->unknown_0C < arg2 ? arg0->unknown_0C : arg2;
    } else {
        size = 0;
        if (arg0->unknown_1C != NULL)
            arg0->unknown_1C(arg0->unknown_20, -3);
    }
    *arg3 = size;
    func_0016EF70();
    return size == arg2;
}
