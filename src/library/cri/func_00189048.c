#include "common.h"

typedef struct Info {
    s32 unknown_00;
    s32 unknown_04;
    void *unknown_08;
    void *unknown_0C;
    void *unknown_10;
    s32 unknown_14;
    void *unknown_18;
} Info;

typedef struct Object {
    u8 pad_00[0x8C];
    Info info;
} Object;

typedef struct Result {
    u8 pad_00[0x60];
    Info info;
} Result;

s32 func_001890C0(Object *);
s32 func_00189130(Object *);
s32 func_001891A0(s32);

void func_00189048(Object *arg0, Result *arg1)
{
    Info *result = &arg1->info;
    Info *info;

    result->unknown_00 = func_001890C0(arg0);
    result->unknown_04 = func_00189130(arg0);
    info = &arg0->info;
    result->unknown_08 = info->unknown_08;
    result->unknown_0C = info->unknown_0C;
    result->unknown_10 = info->unknown_10;
    result->unknown_14 = func_001891A0(info->unknown_14);
    result->unknown_18 = (void *)func_001891A0((s32)info->unknown_18);
}
