#include "common.h"

typedef struct Object {
    u8 pad_00[0x5C];
    s32 unknown_5C;
} Object;

s32 *func_00185CF8(void);
s32 func_0018B728(s32);
s32 func_0019AE10(void);

extern s32 D_003DD264;
extern s32 D_003DE8B0;
extern volatile s32 D_003DE8B4;

void func_0018BF10(void)
{
    Object *temp_v0;
    s32 temp_s1;

    temp_s1 = D_003DD264;
    D_003DE8B0 += 1;
    D_003DE8B4 += 1;
    if (temp_s1 == 1) {
        temp_v0 = func_00185CF8();
        if (func_0018B728((u8 *)temp_v0 + 0x5C) != 0) {
            if (D_003DD264 == temp_s1) {
                func_0019AE10();
            }
            temp_v0->unknown_5C = 0;
        }
    }
}
