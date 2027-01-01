#include "common.h"

typedef struct Info {
    s32 unknown_00, unknown_04, unknown_08, unknown_0C, unknown_10, unknown_14, unknown_18, unknown_1C;
} Info;

typedef struct Object {
    u8 pad_00[0x8C];
    Info info;
} Object;

typedef struct Source {
    u8 pad_00[0x3C];
    s32 unknown_3C, unknown_40, unknown_44, unknown_48, unknown_4C, unknown_50, unknown_54;
} Source;

void func_001851D0(Object *arg0, Source *source)
{
    Info *info = &arg0->info;
    s32 value_00, value_04, value_08, value_0C, value_10, value_14, value_18;

    value_08 = source->unknown_44;
    value_14 = source->unknown_50;
    info->unknown_08 = value_08;
    info->unknown_14 = value_14;
    value_0C = source->unknown_48;
    value_18 = source->unknown_54;
    info->unknown_0C = value_0C;
    value_10 = source->unknown_4C;
    value_04 = source->unknown_40;
    value_00 = source->unknown_3C;
    info->unknown_00 = value_00;
    info->unknown_04 = value_04;
    info->unknown_10 = value_10;
    info->unknown_18 = value_18;
    info->unknown_1C = 0;
}
