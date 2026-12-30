#include "m2c_prelude.h"

extern void *D_00428550;

s16 func_00300250(void) {
    void *temp_v0;

    temp_v0 = M2C_FIELD(D_00428550, void **, 0x10);
    if (temp_v0 == NULL) {
        return 0;
    }
    return M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x30), s16 *, 0xC4);
}
