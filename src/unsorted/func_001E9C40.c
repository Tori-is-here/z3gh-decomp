#include "m2c_prelude.h"

s32 func_002399F0();

s32 func_001E9C40(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1FF8) < 2) {
        return 0;
    }
    return func_002399F0();
}
