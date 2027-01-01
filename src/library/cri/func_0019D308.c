#include "common.h"

typedef struct Object {
    u8 pad_00[0x31E8];
    void *unknown_31E8;
} Object;

typedef struct Object2 {
    u8 pad_00[0xDA8];
    s32 unknown_DA8;
    s32 unknown_DAC;
} Object2;

void func_0019D308(Object *arg0, s32 arg1, s32 arg2)
{
    Object2 *temp_v1;

    temp_v1 = arg0->unknown_31E8;
    if (temp_v1 != NULL) {
        if (temp_v1->unknown_DA8 < 0) {
            temp_v1->unknown_DA8 = arg1;
        }
        if (temp_v1->unknown_DAC < 0) {
            temp_v1->unknown_DAC = arg2;
        }
    }
}
