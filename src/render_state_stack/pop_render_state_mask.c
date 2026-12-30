#include "m2c_prelude.h"

extern s32 D_004282C4;
extern s32 D_004282CC;

void pop_render_state_mask(void) {
    D_004282CC -= 1;
    D_004282C4 -= 4;
}
