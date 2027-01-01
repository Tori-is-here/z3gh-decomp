#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Methods {
    u8 pad_00[0x24];
    s32 (*unknown_24)(Stream *, s32);
} Methods;

extern s32 D_003DEB08;

s32 func_00192F88(Stream *, u8 *, s32);

s32 func_00192EE0(Stream *arg0, u8 *arg1, s32 arg2)
{
    s32 size;

    if (arg0->methods->unknown_24(arg0, 0) < arg2)
        return 0;
    size = func_00192F88(arg0, arg1, arg2);
    if (size == 0)
        return 0;
    arg2 -= size;
    arg1 += size;
    if (arg2 > 0) {
        if (func_00192F88(arg0, arg1, arg2) != arg2)
            D_003DEB08++;
    }
    return 1;
}
