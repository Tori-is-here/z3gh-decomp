#include "common.h"

typedef struct Info {
    u8 pad_00[8];
    s32 width;
    s32 height;
    s32 count;
    u8 pad_14[0x10];
    s32 format;
} Info;

s32 func_00182F20(s32);
void *func_00184938(s32, s32);

extern s32 D_003DD218;
extern s32 D_003DD21C;
extern void *D_003DD228[];

s32 func_00183338(s32 arg0, Info *arg1, void **arg2)
{
    s32 result = 0;
    s32 i;
    s32 size;
    s32 kind;
    void *item;
    s32 columns;
    s32 rows;
    s32 width = arg1->width;
    s32 height = arg1->height;
    s32 count = arg1->count;

    kind = func_00182F20(arg1->format);
    columns = width / 16;
    rows = height / 16;
    if (kind == 2) {
        size = columns * rows * 1024 + 64;
    } else {
        size = columns * rows * 384 + 64;
    }
    if (D_003DD218 != 0) {
        if (D_003DD218 < count + 2 || D_003DD21C < size) {
            result = -1;
        } else {
            for (i = 0; i < count; i++) {
                arg2[i] = D_003DD228[i];
                if (arg2[i] == 0) {
                    result = -1;
                }
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            arg2[i] = func_00184938(arg0, size);
            if (arg2[i] == 0) {
                result = -1;
            }
        }
    }
    return result;
}
