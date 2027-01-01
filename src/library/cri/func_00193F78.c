#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    u8 pad_08[24];
    s32 unknown_20;
} Object;

typedef struct Output {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s16 unknown_0C;
    s16 unknown_0E;
} Output;

void func_00193F78(Object *arg0, Output *arg1)
{
    s32 width;
    s32 height;
    s32 luma;
    s32 chroma;

    width = (arg0->unknown_00 + 15) / 16;
    luma = (width * 16 + 63) / 64;
    chroma = (width * 8 + 63) / 64;
    height = (arg0->unknown_04 + 15) / 16;
    arg1->unknown_0E = luma * 64;
    arg1->unknown_0C = chroma * 64;
    arg1->unknown_08 = arg0->unknown_20;
    arg1->unknown_00 = arg1->unknown_08 + luma * height * 1024;
    arg1->unknown_04 = arg1->unknown_00 + chroma * height * 512;
}
