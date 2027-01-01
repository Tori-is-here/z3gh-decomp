#include "common.h"

typedef struct Object {
    u8 pad_00[0x288];
    s32 unknown_288;
    s32 unknown_28C;
    s32 unknown_290;
    s32 unknown_294;
} Object;

void func_0019E788(Object *arg0, s32 arg1)
{
    s32 delta;
    s32 step;

    if (arg0->unknown_288 == -5) {
        arg0->unknown_288 = arg1;
        return;
    }
    delta = arg1 - arg0->unknown_288;
    if (delta == 0)
        return;
    arg0->unknown_288 = arg1;
    arg0->unknown_290 = delta < arg0->unknown_290 ? arg0->unknown_290 : delta;
    arg0->unknown_294 = arg0->unknown_294 < delta ? arg0->unknown_294 : delta;
    if (arg0->unknown_28C == 0x7FFFFFFF) {
        arg0->unknown_28C = delta;
    } else if (delta < arg0->unknown_28C) {
        step = (arg0->unknown_28C - delta) / 8;
        if (step == 0)
            arg0->unknown_28C = delta;
        else
            arg0->unknown_28C -= step;
    } else {
        arg0->unknown_28C = delta;
    }
}
