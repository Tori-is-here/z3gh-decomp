#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
} Object;
s32 func_00191F78(Object *);
s32 func_00191D58(s32, s32);
s32 func_0019E0E8(Object *, s32);
s32 func_0019AC50(Object *);
s32 func_0019C4B8(Object *);
s32 func_0019C548(Object *);
s32 func_0019C438(Object *arg0)
{
    s32 result;
    if (func_00191F78(arg0) != 0)
        return func_00191D58(0, -0xFFFECE);
    if (func_0019E0E8(arg0, 0x2F) == 1)
        result = func_0019AC50(arg0);
    else
        result = func_0019C4B8(arg0);
    arg0->unknown_44 = 1;
    return result;
}
