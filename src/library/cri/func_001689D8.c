#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s8 unknown_08;
} Object;

s32 strlen_001284F0(const char *);

s32 func_001689D8(Object *arg0)
{
    if (strlen_001284F0(arg0) != 0x11) {
        return 0;
    }
    return arg0->unknown_08 == 0x2E;
}
