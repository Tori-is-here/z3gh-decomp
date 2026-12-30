#include "m2c_prelude.h"

extern s32 D_004282C0;
extern s32 D_004282C8;

void pop_render_state_record(void) {
    D_004282C8 -= 1;
    D_004282C0 -= 0x50;
}
