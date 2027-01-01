#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 unknown_08;
    u8 pad_0C[0x34];
    s32 unknown_40;
    u8 pad_44[0x8];
    s32 unknown_4C;
    u8 pad_50[0x25];
    s8 unknown_75;
} Object;

s32 func_0016B218(s32);
void func_00186D18();
void func_0018B740(s32 *);
s32 func_0019C920(s32);
s32 func_0019DDB8(s32);
extern s32 D_0041E7B0;

void func_0018BC18(Object *arg0)
{
    s32 temp_s1;

    temp_s1 = arg0->unknown_40;
    if (arg0->unknown_75 == 1) {
        if (func_0016B218(arg0->unknown_4C) == 0) {
            if (func_0019C920(temp_s1) != 0) {
                func_0018B740(&D_0041E7B0);
            }
            arg0->unknown_75 = 0;
        }
    } else {
        func_00186D18();
    }
    if (func_0019DDB8(temp_s1) == 6) {
        arg0->unknown_08 = 3;
    }
}
