#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
} Object;

typedef struct Object2 {
    u8 pad_00[0x4];
    s32 (*unknown_04)(void *);
} Object2;

void *func_0018B400();
void *func_0018B410();

void func_0018AD78(void)
{
    s32 (*temp_v0_3)(void *);
    s32 temp_v0_2;
    s32 temp_v1;
    Object *temp_s0;
    Object2 *temp_v0;

    temp_s0 = func_0018B400();
    temp_v0 = func_0018B410();
    if (temp_v0 != NULL) {
        temp_v0_2 = temp_s0->unknown_04;
        temp_v1 = temp_v0_2 - 1;
        if (temp_v0_2 != 0) {
            temp_s0->unknown_04 = temp_v1;
            if (temp_v1 == 0) {
                temp_v0_3 = temp_v0->unknown_04;
                if (temp_v0_3 != NULL) {
                    temp_v0_3(temp_v0);
                }
            }
        }
    }
}
