#include "common.h"

typedef struct Object {
    s32 unknown_00;
    u8 pad_04[0x4];
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
} Object;

Object *func_00192780(void *);

s32 func_00192720(void *arg0, s32 arg1)
{
    Object *object = func_00192780(arg0);

    if (object->unknown_00 == 0 && (object->unknown_10 != 0 || object->unknown_14 != 0))
        return 0;
    return arg1 == object->unknown_08 + object->unknown_0C;
}
