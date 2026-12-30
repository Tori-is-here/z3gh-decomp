#include "m2c_prelude.h"

extern u8 *D_004282C4;
extern s32 D_004282CC;

void push_render_state_mask(s32 arg0, s32 arg1) {
    u8 *temp_a3;

    temp_a3 = D_004282C4;
    D_004282C4 = temp_a3 + 4;
    M2C_FIELD(temp_a3, s32 *, 4) = (s32) (M2C_FIELD(temp_a3, s32 *, 4) & ~arg0);
    M2C_FIELD(temp_a3, s32 *, 4) = (s32) (M2C_FIELD(temp_a3, s32 *, 4) | arg0);
    M2C_FIELD(temp_a3, s32 *, 4) = (s32) (M2C_FIELD(temp_a3, s32 *, 4) & ~arg1);
    D_004282CC += 1;
}
