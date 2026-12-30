#include "m2c_prelude.h"

extern void *D_00428480;

s32 is_hyper_control_transition_pending(void) {
    if ((D_00428480 != NULL) && (M2C_FIELD(D_00428480, s32 *, 8) != 0)) {
        return 1;
    }
    return 0;
}
