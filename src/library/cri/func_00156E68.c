#include "common.h"

typedef struct Object {
    u8 pad_00[1];
    s8 state;
    u8 pad_02[1];
    s8 unknown_03;
    void *unknown_04;
    u8 pad_08[0xC];
    s32 position;
    u8 pad_18[8];
    s32 length;
} Object;

s32 func_0015E150(void *);
s32 func_0015E178(void *);
void func_001567B0(Object *);

void func_00156E68(Object *arg0)
{
    s32 state;
    s32 length;

    if (arg0->state == 2) {
        arg0->state = func_0015E150(arg0->unknown_04);
        arg0->length = func_0015E178(arg0->unknown_04) - arg0->position;
        if (arg0->state == 3 || arg0->state == 4) {
            arg0->position += arg0->length;
            func_001567B0(arg0);
        }
    }
    if (arg0->unknown_03 == 1) {
        state = func_0015E150(arg0->unknown_04);
        if (state == 1) {
            arg0->length = func_0015E178(arg0->unknown_04) - arg0->position;
            func_001567B0(arg0);
            arg0->state = state;
            arg0->unknown_03 = 0;
        }
    }
}
