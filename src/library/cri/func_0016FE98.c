#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s8 unknown_04;
} Object;

void *memset(void *, s32, u32);

void func_0016FE98(Object *arg0)
{
    if (arg0 != NULL) {
        memset(arg0, 0, 0x30U);
        arg0->unknown_04 = 0;
    }
}
