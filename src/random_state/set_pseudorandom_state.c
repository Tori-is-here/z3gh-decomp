#include "m2c_prelude.h"

extern s32 D_00427908;

s32 set_pseudorandom_state(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_00427908;
    D_00427908 = arg0;
    return temp_v0;
}
