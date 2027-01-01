#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    u8 pad_02[0x6];
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
} Object;

void func_00192010(s32);
void func_001903D8(s32, s32, s32);
void func_00192028();

void func_00190338(s32 arg0, s32 arg1, Object *arg2)
{
    s32 stack[4];
    s32 temp_a1;

    func_00192010(stack);
    func_001903D8(arg0, arg1, arg2);
    temp_a1 = arg2->unknown_08;
    if (temp_a1 == 0) {
        if (arg2->unknown_0C == 0) {
            if (arg2->unknown_10 == -1) {
                goto block_3;
            }
        } else {
            goto block_4;
        }
    } else {
    block_3:
    block_4:
        arg2->unknown_00 = 1;
    }
    if ((temp_a1 != 0) || (arg2->unknown_0C != 0)) {
        arg2->unknown_01 = 1;
    }
    func_00192028(stack);
}
