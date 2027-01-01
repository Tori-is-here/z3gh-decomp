#include "common.h"

typedef struct Object {
    u8 pad_00[0x98];
    s16 unknown_98;
} Object;

void func_00152AD0(void *);
void ADXB_ExecOneAhx(void *);
void func_00152F38(void *);
void func_00150CE0(void *);
void func_00151748(void *);
void func_00153920(void *);
void func_00150150(s32 *);

void func_00152C10(Object *arg0)
{
    s16 temp_v1;

    temp_v1 = arg0->unknown_98;
    if (temp_v1 == 0) {
        func_00152AD0(arg0);
        return;
    }
    if (temp_v1 == 0xA) {
        ADXB_ExecOneAhx(arg0);
        return;
    }
    if (temp_v1 == 2) {
        func_00152F38(arg0);
        return;
    }
    if (temp_v1 == 3) {
        func_00150CE0(arg0);
        return;
    }
    if (temp_v1 == 4) {
        func_00151748(arg0);
        return;
    }
    if (temp_v1 == 1) {
        func_00153920(arg0);
        return;
    }
    if (temp_v1 == 0xF) {
        func_00150150(arg0);
        return;
    }
}
