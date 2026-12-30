#include "m2c_prelude.h"

s32 func_002A7A50();

s32 func_002AA8A0(u8 *arg0, u8 *arg1) {
    if (func_002A7A50(*M2C_FIELD(arg1, s32 **, 0x2C)) == 0) {
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        return 1;
    }
    return 3;
}
