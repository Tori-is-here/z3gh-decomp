#include "common.h"

typedef struct Object {
    s16 unknown_00;
    u8 pad_02[0x6];
    s32 unknown_08;
} Object;

void func_00162EC8(s32);
void memset(void *, s32, s32);

void func_00151C68(Object *arg0)
{
    s32 temp_a0;

    if (arg0 != NULL) {
        temp_a0 = arg0->unknown_08;
        arg0->unknown_08 = 0;
        func_00162EC8(temp_a0);
        memset(arg0, 0, 0xF4);
        arg0->unknown_00 = 0;
    }
}
