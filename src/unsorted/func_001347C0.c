#include "m2c_prelude.h"

extern s32 D_00427EDC;

s32 func_001347C0(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_00427EDC;
    D_00427EDC = arg0;
    return temp_v0;
}
