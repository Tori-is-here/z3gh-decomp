#include "common.h"

typedef struct Inner {
    s32 first;
    void *second;
} Inner;

typedef struct Object {
    u8 pad_00[0x54];
    Inner *inner;
} Object;

Object *func_001991D8(void *);

void func_00199158(void *arg0, s32 *arg1, void **arg2)
{
    Object *object = func_001991D8(arg0);
    Inner *inner;

    if (object == 0) {
        *arg1 = 0;
        *arg2 = 0;
        return;
    }
    inner = object->inner;
    if (inner == 0) {
        *arg1 = 0;
        *arg2 = 0;
        return;
    }
    *arg1 = inner->first;
    *arg2 = inner->second;
}
