#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C70];
    s32 unknown_1C70;
} Object;

s32 func_001999F0(void *);

s32 func_0019A330(s32 arg0, s32 arg1, Object *arg2)
{
    func_001999F0(arg2->unknown_1C70 + 0x1038);
    return 1;
}
