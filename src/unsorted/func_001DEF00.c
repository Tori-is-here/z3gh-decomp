#include "m2c_prelude.h"

void func_001DEF00(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1FEE) = (s16) M2C_FIELD(arg0, s16 *, 0x1FEC);
    M2C_FIELD(arg0, s16 *, 0x1FEC) = 0;
    M2C_FIELD(arg0, s16 *, 0x1FF0) = 0;
}
