#include "common.h"

typedef struct Object {
    u8 pad_00[0x31E8];
    void *unknown_31E8;
} Object;

typedef struct Object2 {
    u8 pad_00[0xDC4];
    s32 unknown_DC4;
} Object2;

void func_00191D58(s32, s32);
s32 func_00191F78();

void func_0019DB80(Object *arg0, s32 arg1)
{
    Object2 *temp_a0;

    if (func_00191F78() != 0) {
        func_00191D58(0, 0xFF00015C);
        return;
    }
    temp_a0 = arg0->unknown_31E8;
    if (temp_a0 != NULL) {
        temp_a0->unknown_DC4 = arg1;
    }
}
