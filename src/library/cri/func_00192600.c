#include "common.h"

typedef struct Object {
    u8 pad_00[0x28];
    s32 unknown_28;
} Object;

s32 func_001926E0(const u8 *, s32);
s32 func_0017E840(const u8 *);
s32 func_00192720(Object *, const u8 *);

void func_00192600(Object *arg0, const u8 *arg1, s32 arg2, s32 *arg3)
{
    s32 i;
    s32 start;

    *arg3 = (s32)0;
    start = (s32)arg0->unknown_28;
    if (arg2 >= start + 3) {
        if (func_001926E0(arg1, start) != 0) {
            *arg3 = (s32)start;
            return;
        }
    }
    for (i = 0; arg2 >= 4; i++, arg2--, arg1++) {
        if (func_0017E840(arg1) & 0xD0000) {
            *arg3 = (s32)i;
            return;
        }
    }
    if (arg2 > 0 && arg2 <= 3 && func_00192720(arg0, arg1 + arg2) != 0)
        i += arg2;
    *arg3 = (s32)i;
}
