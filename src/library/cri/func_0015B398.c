#include "common.h"

typedef struct Object {
    u8 unknown_00;
    s8 unknown_01;
    u8 pad_02[2];
    void *unknown_04;
} Object;

s32 func_001522E0(void *);
s16 func_001522E8(void *);

s32 func_0015B398(Object *arg0)
{
    if (func_001522E0(arg0->unknown_04) > 0 && (arg0->unknown_01 == 2 || arg0->unknown_01 == 3))
        return func_001522E8(arg0->unknown_04);
    return 0;
}
