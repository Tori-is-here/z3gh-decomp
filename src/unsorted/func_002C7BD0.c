#include "m2c_prelude.h"

extern void (*D_00426590[6])(void);

void func_002C7BD0(void *arg0) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    if ((temp_v1 >= 0) && (temp_v1 < 6)) {
        D_00426590[temp_v1]();
    }
}
