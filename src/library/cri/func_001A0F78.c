#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[0x194];
    s32 unknown_1A8;
} Object;

s32 func_001A0FD8(void *);

void func_001A0F78(Object *arg0, s32 arg1)
{
    s32 *var_v1;
    s32 var_a0;

    var_a0 = 0;
    if (arg0->unknown_10 > 0) {
        var_v1 = (u8 *)arg0 + 0x18;
        do {
            var_a0 += 1;
            *var_v1 -= arg1;
            var_v1 = (s32 *)((u8 *)var_v1 + 4);
        } while (var_a0 < arg0->unknown_10);
    }
    arg0->unknown_1A8 = func_001A0FD8(arg0);
}
