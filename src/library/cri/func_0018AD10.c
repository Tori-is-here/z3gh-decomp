#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
} Object;

void *func_0018B400();
s32 (**func_0018B410())();

void func_0018AD10(void)
{
    s32 (**temp_v0)();
    s32 (*temp_v1)();
    Object *temp_s0;

    temp_s0 = func_0018B400();
    temp_v0 = func_0018B410();
    if ((temp_v0 != NULL) && (temp_s0->unknown_04 == 0)) {
        temp_v1 = *temp_v0;
        if (temp_v1 != NULL) {
            temp_v1();
        }
        temp_s0->unknown_04 = (s32)(temp_s0->unknown_04 + 1);
    }
}
