#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 unknown_14[0xC];
    u8 unknown_20[0x80];
    u8 unknown_A0[1];
} Object;

s32 func_0017E840(s32);
s32 func_0017D150(void *, s32, s32 *);
s32 func_0017D5B0(void *, s32, s32 *);
s32 func_0017DBF0(void *, s32, s32 *, s32);

s32 func_0017D060(Object *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4)
{
    s32 result = 0;
    u32 kind;

    *arg3 = 0;
    *arg4 = kind = func_0017E840(arg1);
    switch (kind) {
    case 0x10000:
        func_0017D150(arg0->unknown_14, arg1, arg3);
        result = 1;
        break;
    case 0x20000:
        func_0017D5B0(arg0->unknown_20, arg1, arg3);
        result = 1;
        break;
    case 0x40000:
        func_0017DBF0(arg0->unknown_A0, arg1, arg3, arg0->unknown_10);
        break;
    }
    return result;
}
