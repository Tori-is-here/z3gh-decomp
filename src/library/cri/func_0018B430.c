#include "common.h"

typedef struct Object {
    s32 unknown_00;
    u8 pad_04[0x10];
    s32 unknown_14;
} Object;

s32 func_0018B410(void);

s32 func_0018B430(Object *arg0)
{
    s32 var_v0;

    var_v0 = func_0018B410();
    if (var_v0 == 0) {
        return var_v0;
    }
    var_v0 = 0;
    if (arg0->unknown_00 != 1) {
        return var_v0;
    }
    var_v0 = arg0->unknown_14 != 0;
    return var_v0;
}
