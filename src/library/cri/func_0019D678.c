#include "common.h"

typedef struct Object {
    u8 pad_00[0xD98];
    s32 unknown_D98;
    u8 pad_D9C[0x14];
    s32 unknown_DB0;
} Object;

void func_0019D2F0(s32 *, s32 *);

void func_0019D678(Object *arg0, s32 *arg1)
{
    s32 stack[4];
    *arg1 = 0;
    if ((arg0 != 0) && (func_0019D2F0(arg0, stack), (stack[0] != 0))) {
        if (arg0->unknown_DB0 == 0) {
            if (arg0->unknown_D98 > 0) {
                goto block_5;
            }
        } else {
        block_5:
            *arg1 = 1;
        }
    }
}
