#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Methods {
    u8 pad_00[0x14];
    void (*unknown_14)(Stream *);
} Methods;

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    u8 pad_02[0x1];
    s8 unknown_03;
    s32 unknown_04;
    u8 pad_08[0xC];
    s32 unknown_14;
    Stream *unknown_18[1];
    u8 pad_1C[0x30];
    s32 unknown_4C;
    u8 pad_50[0x21];
    s8 unknown_71;
    u8 pad_72[0x2];
    s32 unknown_74;
    u8 pad_78[0x14];
    s32 unknown_8C;
    s32 unknown_90;
    u8 pad_94[0x8];
    s32 unknown_9C;
    s32 unknown_A0;
    s32 unknown_A4;
} Object;

void func_0015A220(s32, s32);
void func_0015A2E0(s32);
void ADXAMP_Start(s32);

extern s32 D_003BB414;

static inline void call(Object *arg0, s32 i)
{
    Stream *stream = arg0->unknown_18[i];

    stream->methods->unknown_14(stream);
}

void func_0015F888(Object *arg0, s32 arg1)
{
    s32 i;
    for (i = 0; i < arg0->unknown_03; i++) {
        call(arg0, i);
    }
    func_0015A220(arg0->unknown_04, arg1);
    arg0->unknown_14 = arg1;
    func_0015A2E0(arg0->unknown_04);
    arg0->unknown_01 = 1;
    arg0->unknown_8C = 0x7FFFFFFF;
    arg0->unknown_90 = -1;
    arg0->unknown_4C = 0;
    arg0->unknown_71 = 0;
    arg0->unknown_9C = 0;
    arg0->unknown_A4 = 0;
    arg0->unknown_A0 = D_003BB414;
    if (arg0->unknown_74 != 0)
        ADXAMP_Start(arg0->unknown_74);
}
