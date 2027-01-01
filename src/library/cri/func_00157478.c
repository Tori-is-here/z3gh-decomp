#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    void *unknown_04;
} Object;

s32 func_0015EAF8(void *);

s32 func_00157478(Object *arg0)
{
    if (arg0 == NULL)
        return 0;
    if (arg0->unknown_04 == NULL)
        return 0;
    return func_0015EAF8(arg0->unknown_04);
}
