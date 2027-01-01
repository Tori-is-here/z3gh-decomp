#include "common.h"

typedef struct Chunk {
    u8 *data;
    s32 size;
} Chunk;

typedef struct Ring {
    u8 pad_00[12];
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    u8 *unknown_1C;
    s32 unknown_20;
    u8 pad_24[4];
    s32 unknown_28;
    u8 pad_2C[4];
    s32 unknown_30;
    u8 pad_34[4];
    void (*unknown_38)(void *, s32);
    void *unknown_3C;
} Ring;

void func_0016EF58(void);
void func_0016EF70(void);

void func_0016FA48(Ring *arg0, s32 arg1, Chunk *arg2)
{
    s32 position;

    if (arg2->size <= 0 || arg2->data == 0)
        return;
    func_0016EF58();
    if (arg1 == 0) {
        position = (arg0->unknown_14 + arg0->unknown_20 - arg2->size) % arg0->unknown_20;
        if (position == (arg2->data - arg0->unknown_1C) % arg0->unknown_20) {
            arg0->unknown_14 = position;
            arg0->unknown_10 += arg2->size;
        } else if (arg0->unknown_38 != 0)
            arg0->unknown_38(arg0->unknown_3C, -3);
        arg0->unknown_28 -= arg2->size;
    } else if (arg1 == 1) {
        position = (arg0->unknown_18 + arg0->unknown_20 - arg2->size) % arg0->unknown_20;
        if (position == (arg2->data - arg0->unknown_1C) % arg0->unknown_20) {
            arg0->unknown_18 = position;
            arg0->unknown_0C += arg2->size;
        } else if (arg0->unknown_38 != 0)
            arg0->unknown_38(arg0->unknown_3C, -3);
        arg0->unknown_30 -= arg2->size;
    } else {
        arg2->size = 0;
        arg2->data = 0;
        if (arg0->unknown_38 != 0)
            arg0->unknown_38(arg0->unknown_3C, -3);
    }
    func_0016EF70();
}
