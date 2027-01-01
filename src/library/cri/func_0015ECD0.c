#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
} Object;

s32 func_00168BF8(s32, s32, s32, s32);

s32 func_0015ECD0(Object *arg0)
{
    s32 var_s0;

    var_s0 = 0;
    if (arg0 != NULL) {
        var_s0 = func_00168BF8(arg0->unknown_00, arg0->unknown_08, arg0->unknown_0C, arg0->unknown_04);
    } else {
        func_00168BF8((s32)arg0, 0, 0, 0);
    }
    return var_s0;
}
