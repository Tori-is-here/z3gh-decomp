#include "m2c_prelude.h"

extern void *D_00428508;

s32 func_002E9FE0(void) {
    if (D_00428508 == NULL) {
        return 0;
    }
    return M2C_FIELD(D_00428508, s32 *, 8);
}
