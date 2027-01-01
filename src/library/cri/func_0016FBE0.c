#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
    s32 unknown_24;
    u8 pad_28[0x10];
    void (*unknown_38)(void *, s32);
    void *unknown_3C;
} Object;

void func_0016EF58(void);
void func_0016EF70(void);

s32 func_0016FBE0(Object *arg0, s32 arg1, s32 arg2, s32 *arg3)
{
    s32 size;

    func_0016EF58();
    if (arg1 == 0) {
        size = arg0->unknown_20 - arg0->unknown_14 + arg0->unknown_24;
        if (arg0->unknown_10 < size)
            size = arg0->unknown_10;
        size = size < arg2 ? size : arg2;
    } else if (arg1 == 1) {
        size = arg0->unknown_20 - arg0->unknown_18 + arg0->unknown_24;
        if (arg0->unknown_0C < size)
            size = arg0->unknown_0C;
        size = size < arg2 ? size : arg2;
    } else {
        size = 0;
        if (arg0->unknown_38 != NULL)
            arg0->unknown_38(arg0->unknown_3C, -3);
    }
    *arg3 = size;
    func_0016EF70();
    return size == arg2;
}
