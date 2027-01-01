#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
    u8 pad_48[8];
    void *unknown_50;
} Object;

s32 func_00191F78(Object *);
s32 func_00191D58(Object *, s32);
s32 func_0019AAE8(Object *, s32);

s32 func_0019AA58(Object *arg0, void *arg1)
{
    s32 mode;
    s32 result;

    result = func_00191F78(arg0);
    mode = 1;
    if (result != 0)
        return func_00191D58(0, 0xFF000142);
    if (arg0->unknown_50 != 0)
        mode = 2;
    if (arg1 == 0) {
        if (arg0->unknown_50 == 0)
            return 0;
        mode = 0;
    }
    arg0->unknown_50 = arg1;
    result = func_0019AAE8(arg0, mode);
    arg0->unknown_44 = 1;
    return result;
}
