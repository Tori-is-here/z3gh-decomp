#include "m2c_prelude.h"

extern void *D_00428160;

void clear_bg_cross_fade_state_byte(void) {
    M2C_FIELD(D_00428160, s8 *, 0x89B5) = 0;
}
