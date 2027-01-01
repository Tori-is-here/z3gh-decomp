#include "common.h"

typedef struct SemaParam {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    s32 attribute;
    s32 option;
} SemaParam;

s32 CreateSema(SemaParam *);

typedef struct Object {
    void *unknown_00;
    void *unknown_04;
    s32 unknown_08;
    u8 pad_0C[0x8];
    s32 unknown_14;
    s32 unknown_18;
    u8 pad_1C[0x24];
    s32 unknown_40;
    u8 pad_44[0x4];
    s64 unknown_48;
    void *unknown_50;
    s32 unknown_54;
} Object;

s32 func_001994F0(Object *);

s32 func_00199478(Object *arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    SemaParam param;

    arg0->unknown_00 = (void *)arg1;
    arg0->unknown_18 = arg3 * 0x800;
    arg0->unknown_08 = arg3;
    arg0->unknown_04 = (void *)((arg2 & 0x0FFFFFFF) | 0x20000000);
    arg0->unknown_50 = (void *)arg4;
    arg0->unknown_54 = arg5;
    param.init_count = 1;
    param.max_count = 1;
    arg0->unknown_40 = CreateSema(&param);
    func_001994F0(arg0);
    arg0->unknown_48 = 0;
    return 1;
}
