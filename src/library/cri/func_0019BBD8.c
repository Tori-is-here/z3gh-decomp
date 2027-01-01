#include "common.h"

typedef struct Info {
    u8 pad_00[0x14];
    s32 unknown_14;
    s32 unknown_18;
} Info;

typedef struct Object {
    u8 pad_000[0x9A0];
    Info info;
} Object;

s32 func_001A0878(Object *, s32);
s32 func_0019E0E8(Object *, s32);

s32 func_0019BBD8(Object *arg0)
{
    Info *info = &arg0->info;
    s32 first;
    s32 second;
    u32 kind;
    s32 result;

    if (info->unknown_18 == 0 && info->unknown_14 == 0)
        return 1;
    first = func_001A0878(arg0, 6);
    second = func_001A0878(arg0, 7);
    kind = func_0019E0E8(arg0, 25);
    result = 0;
    switch (kind) {
    case 1:
        result = second;
        break;
    case 2:
        result = first;
        break;
    case 3:
        result = second | first;
        break;
    case 0:
        result = second & first;
        break;
    }
    return result;
}
