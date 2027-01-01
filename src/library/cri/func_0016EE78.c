#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    void *unknown_08;
} Object;

extern s32 D_003D08D0;
extern s32 D_003D08D8;

s32 func_0016EE78(s32 arg0, s32 arg1)
{
    Object *element1;
    s32 var_v0;

    if (D_003D08D8 == 1) {
        var_v0 = 0;
        if (D_003D08D0 <= 0) {
            return var_v0;
        }
    }
    element1 = arg0 + (arg1 * 4);
    var_v0 = (*(s32 *)((u8 *)element1->unknown_08 + 8));
    return var_v0;
}
