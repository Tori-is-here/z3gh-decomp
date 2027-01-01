#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    s8 unknown_02;
    u8 pad_03[0x25];
    s32 unknown_28;
    s32 unknown_2C;
    u8 pad_30[0x4];
    s32 unknown_34;
} Object;

void func_0015E2B8(s32);
void func_0016B018(void *);
void func_0016B640(s32 *);
extern s32 D_0041B3C8;

void func_0016B0C0(Object *arg0)
{
    s32 temp_a0;

    if (arg0 == NULL) {
        func_0016B640(&D_0041B3C8);
        return;
    }
    if (arg0->unknown_01 != 0) {
        temp_a0 = arg0->unknown_28;
        arg0->unknown_01 = 0;
        if ((temp_a0 != 0) && (arg0->unknown_02 == 1)) {
            func_0015E2B8(temp_a0);
            arg0->unknown_02 = 0;
        }
        arg0->unknown_2C = 0;
        func_0016B018(arg0);
        arg0->unknown_34 = 0;
    }
}
