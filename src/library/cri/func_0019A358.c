#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C70];
    s32 unknown_1C70;
} Object;

s32 func_00199AF0(s32);

s32 func_0019A358(s32 arg0, s32 arg1, Object *arg2)
{
    func_00199AF0(arg2->unknown_1C70 + 0x1038);
    return 1;
}
