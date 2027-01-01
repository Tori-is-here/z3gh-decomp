#include "common.h"

typedef struct Block {
    u8 *data;
    s32 size;
} Block;

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    s32 unknown_10;
    u8 *unknown_14;
    s32 unknown_18;
    void (*unknown_1C)(void *, s32);
    void *unknown_20;
} Object;

void func_0016EF58(void);
void func_0016EF70(void);

void func_0016F1D0(Object *arg0, s32 arg1, s32 arg2, Block *arg3)
{
    func_0016EF58();
    if (arg1 == 0) {
        arg3->size = 0;
        arg3->data = NULL;
    } else if (arg1 == 1) {
        arg3->size = arg0->unknown_0C < arg2 ? arg0->unknown_0C : arg2;
        arg3->data = arg0->unknown_14 + arg0->unknown_10;
        arg0->unknown_10 += arg3->size;
        arg0->unknown_0C -= arg3->size;
    } else {
        arg3->size = 0;
        arg3->data = NULL;
        if (arg0->unknown_1C != NULL)
            arg0->unknown_1C(arg0->unknown_20, -3);
    }
    func_0016EF70();
}
