#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Block {
    void *data;
    s32 size;
} Block;

typedef struct Methods {
    u8 pad_00[0x20];
    void (*unknown_20)(Stream *, s32, Block *);
} Methods;

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    s8 unknown_03;
    Stream *unknown_04;
    Stream *unknown_08;
    Block unknown_0C;
    Block unknown_14;
    s32 pad_1C[4];
    s32 unknown_2C;
    s32 pad_30[3];
    s32 unknown_3C;
} Object;

s32 sceSifDmaStat(s32);

void func_00166BE0(Object *arg0)
{
    arg0->unknown_01 = 0;
    if (arg0->unknown_02 == 1) {
        while (sceSifDmaStat(arg0->unknown_2C) >= 0)
            ;
        arg0->unknown_04->methods->unknown_20(arg0->unknown_04, 0, &arg0->unknown_0C);
        arg0->unknown_0C.data = NULL;
        arg0->unknown_0C.size = 0;
        arg0->unknown_08->methods->unknown_20(arg0->unknown_08, 1, &arg0->unknown_14);
        arg0->unknown_14.data = NULL;
        arg0->unknown_14.size = 0;
        arg0->unknown_3C += arg0->unknown_0C.size;
        arg0->unknown_02 = 0;
    }
}
