#include "common.h"

typedef struct Interface Interface;
typedef struct Methods {
    u8 pad_00[0x18];
    void (*unknown_18)(Interface *, s32, s32, s32 *);
    void *unknown_1C;
    void (*unknown_20)(Interface *, s32, s32 *);
} Methods;

struct Interface {
    Methods *methods;
};

s32 func_0017C8F8(s32, void *, s32);

s32 func_00192F88(Interface *arg0, void *arg1, s32 arg2)
{
    s32 chunk[2];

    arg0->methods->unknown_18(arg0, 0, arg2, chunk);
    func_0017C8F8(chunk[0], arg1, chunk[1]);
    arg0->methods->unknown_20(arg0, 1, chunk);
    return chunk[1];
}
