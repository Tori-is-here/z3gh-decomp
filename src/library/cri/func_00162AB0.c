#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    u8 pad_02[0x6];
    u8 *unknown_08;
    u8 pad_0C[0x54];
    s16 unknown_60;
    u8 pad_62[0x32];
    void *unknown_94;
} Object;

s8 func_0015E150(u8 *);
s8 func_0016B1E8(void *);

void func_00162AB0(Object *arg0)
{
    u8 *temp_v0;
    void *temp_a0;

    temp_v0 = arg0->unknown_08;
    if ((temp_v0 != 0) && (func_0015E150(temp_v0) == 4)) {
        arg0->unknown_60 = -1;
        arg0->unknown_01 = 6;
    }
    temp_a0 = arg0->unknown_94;
    if ((temp_a0 != 0) && (func_0016B1E8(temp_a0) == 3)) {
        arg0->unknown_60 = -1;
        arg0->unknown_01 = 6;
    }
}
