#include "common.h"

typedef struct Output {
    u8 *data;
    s32 unknown_04;
    s32 stride;
} Output;

typedef struct Image {
    u8 *data;
    s32 width;
    s32 height;
} Image;

void func_00173590(u8 *, u8 *, s32);

void func_00175D58(Output *arg0, Image *arg1, u32 arg2)
{
    u8 *temp = arg0->data;
    s32 rows = arg1->width / 16;
    u8 *source = arg1->data;
    s32 i = 0;
    s32 columns = arg1->height / 16;

    for (; rows > i; i++) {
        s32 j = 0;
        for (temp = arg0->stride * (i * 24) + arg0->data; columns > j; j++) {
            func_00173590(temp, source, arg2);
            temp += 0x180;
            source += 0x400;
        }
    }
}
