#include "common.h"

typedef struct Object {
    s8 unknown_00;
    u8 pad_01[0x13];
    s32 unknown_14;
    u8 pad_18[0x70];
    s8 *unknown_88;
} Object;

s8 *func_0015BBD8();
extern s8 D_003C6108;

s8 *func_0015BD20(s32 arg0)
{
    s32 var_a3;
    s32 var_v1;
    Object *var_a0;
    s8 *var_a1;
    s8 *var_a2;
    s8 *var_v0;

    var_v0 = func_0015BBD8();
    if (var_v0 != NULL) {
        var_a0 = &D_003C6108;
        var_a3 = 0;
        if (D_003C6108 != 0) {
            var_a2 = &D_003C6108;
            var_a1 = &D_003C6108;
        loop_3:
            var_a3 += 1;
            var_a2 += 0x90;
            var_v1 = var_a3 < 0x10;
            var_a1 += 0x90;
            if (var_v1 != 0) {
                var_a0 = var_a1;
                if (*var_a2 == 0) {

                } else {
                    goto loop_3;
                }
            }
        } else {
            var_v1 = 1;
        }
        var_a0->unknown_14 = arg0;
        var_a0->unknown_88 = var_v0;
        if (var_v1 != 0) {
            var_a0->unknown_00 = 1;
            return var_a0;
        }
        var_v0 = NULL;
        /* Duplicate return node #11. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
