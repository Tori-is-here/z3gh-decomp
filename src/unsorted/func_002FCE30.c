#include "m2c_prelude.h"

s16 func_002FCE30(void *arg0) {
    if (arg0 == NULL) {
        return 0U;
    }
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), u8 *, 0x174);
}
