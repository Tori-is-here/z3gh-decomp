#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    void *unknown_04;
} Object;

s32 func_001522B8(void *);

s32 func_0015B320(Object *arg0)
{
    if (arg0 == 0) {
        return 0;
    }
    return func_001522B8(arg0->unknown_04);
}
