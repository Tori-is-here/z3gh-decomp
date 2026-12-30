#include "m2c_prelude.h"

extern s32 D_00428270;
extern s32 D_00428274;

s32 func_0021E7B0(s32 arg0) {
    s32 temp_v1;

    temp_v1 = D_00428274 & D_00428270;
    if ((temp_v1 & 0x80000000) && (arg0 == (arg0 & temp_v1))) {
        return 1;
    }
    return 0;
}
