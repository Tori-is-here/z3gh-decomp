#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 (*unknown_10)(s32);
} Object;

void *func_0018B410();

void func_0018AE98(s32 arg0)
{
    s32 (*temp_v0_2)(s32);
    Object *temp_v0;

    temp_v0 = func_0018B410();
    if ((arg0 != 0) && (temp_v0 != NULL)) {
        temp_v0_2 = temp_v0->unknown_10;
        if (temp_v0_2 != NULL) {
            temp_v0_2(arg0);
        }
    }
}
