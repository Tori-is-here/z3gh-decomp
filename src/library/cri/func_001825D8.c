#include "common.h"

typedef struct Object {
    u8 pad_00[0x188];
    s32 unknown_188;
    s32 unknown_18C;
    s32 unknown_190;
    u8 pad_194[0x18];
    s32 unknown_1AC;
    u8 pad_1B0[0x20];
    s32 unknown_1D0;
    u8 pad_1D4[0x7C];
    s32 unknown_250;
    u8 pad_254[0x104];
    s32 unknown_358;
    s32 unknown_35C;
    s32 unknown_360;
    s32 unknown_364;
    u8 pad_368[0x18];
    s32 unknown_380;
    s32 unknown_384;
    u8 pad_388[0xC];
    s32 unknown_394;
    u8 pad_398[0xC];
    s32 unknown_3A4;
} Object;

extern u8 D_004394F0[];

void func_00182370(Object *);
void func_0017CB88(s32 *, const void *, s32);
void func_0017FF28(s32 *);
void func_00182458(s32 *);
void func_00180590(Object *, s32, s32, s32, s32);
void func_001805B8(Object *, s32, s32);

Object *func_001825D8(Object *arg0)
{
    s32 i;

    func_00182370(arg0);
    arg0->unknown_18C = 0;
    func_0017CB88(&arg0->unknown_190, D_004394F0, 16);
    func_0017FF28(&arg0->unknown_250);
    func_00182458(&arg0->unknown_1D0);
    arg0->unknown_380 = 0;
    arg0->unknown_384 = 0;
    arg0->unknown_3A4 = arg0->unknown_1AC;
    arg0->unknown_358 = 0;
    arg0->unknown_35C = 0;
    arg0->unknown_360 = 0;
    arg0->unknown_364 = 0;
    arg0->unknown_394 = 0;
    for (i = 0; i < 4; i++)
        func_00180590(arg0, i, 0, 0, 0);
    func_001805B8(arg0, 0, 0);
    arg0->unknown_188 = 2;
    return arg0;
}
