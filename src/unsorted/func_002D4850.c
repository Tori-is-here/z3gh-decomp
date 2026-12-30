#include "m2c_prelude.h"

extern void *D_004284E8;

s32 func_002D4850(void) {
    if (D_004284E8 != NULL) {
        return M2C_FIELD(D_004284E8, s32 *, 8);
    }
    return -1;
}
