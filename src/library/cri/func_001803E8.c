#include "common.h"

typedef struct Object {
    u8 pad_00[0x2A8];
    s32 unknown_2A8;
} Object;

s32 func_001828E0(void *);
s32 func_00180030(s32, s32);

s32 func_001803E8(Object *arg0, s32 *arg1)
{
    if (func_001828E0(arg0) != 0) {
        return func_00180030(0, -0xFCFDF3);
    }
    *arg1 = arg0->unknown_2A8;
    return 0;
}
