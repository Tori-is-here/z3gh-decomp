#include "common.h"

typedef struct Object {
    u8 pad_00[0x25];
    u8 unknown_25;
} Object;

Object *func_001A2948(void *, s32);
s32 func_001A3188(s32, Object *);

s32 func_001A2F60(void *arg0, u8 arg1, s32 *arg2)
{
    Object *object = func_001A2948(arg0, arg1);

    if (object == NULL)
        return 0;
    if (func_001A3188(arg1, object) == 0)
        return 0;
    *arg2 = object->unknown_25;
    if (*arg2 >= 0x40)
        *arg2 = -1;
    return 1;
}
