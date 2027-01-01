#include "common.h"

typedef struct Info {
    u8 pad_00[0x28];
    s32 unknown_28;
    s32 unknown_2C;
} Info;

typedef struct Object {
    u8 pad_00[0x18];
    s32 unknown_18;
} Object;

Info *func_00185CF8(Object *);

s32 func_00184370(Object *arg0)
{
    Info *info = func_00185CF8(arg0);
    s32 result = 0;

    if (!arg0->unknown_18) {
        if (info->unknown_28) {
        } else {
            result = -1;
        }
        if (!info->unknown_2C)
            result = -1;
    }
    return result;
}
