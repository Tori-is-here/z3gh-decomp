#include "common.h"

typedef struct Interface Interface;
typedef struct Methods {
    u8 pad_00[0x24];
    s32 (*unknown_24)(Interface *, s32 *, s32 *);
} Methods;

struct Interface {
    Methods *methods;
};

s32 func_00187470(Interface *, s32, s32, s32, s32, s32);

s32 func_001873F8(Interface *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 first;
    s32 second;

    arg0->methods->unknown_24(arg0, &first, &second);
    return func_00187470(arg0, arg1, arg2, first, second, arg3);
}
