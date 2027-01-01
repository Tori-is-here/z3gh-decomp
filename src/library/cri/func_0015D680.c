#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
    u8 pad_48[0x38];
    s8 *unknown_80;
    s8 *unknown_84;
} Object;

void func_0015BDC0(s8 *);
s8 *func_0015BD20(s32);

void func_0015D680(Object *arg0, s32 arg1)
{
    s8 *temp_v0;
    s8 *temp_v1;

    arg0->unknown_44 = arg1;
    temp_v0 = arg0->unknown_80;
    if (temp_v0 != 0) {
        func_0015BDC0(temp_v0);
    }
    arg0->unknown_80 = func_0015BD20(arg0->unknown_44);
    temp_v1 = arg0->unknown_84;
    if (temp_v1 != 0) {
        func_0015BDC0(temp_v1);
    }
    arg0->unknown_84 = func_0015BD20(arg0->unknown_44);
}
