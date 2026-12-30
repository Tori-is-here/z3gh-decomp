#include "m2c_prelude.h"

extern M2C_UNK func_002A8E10[];

s32 func_002A8E20(u8 *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &(*func_002A8E10);
    return 3;
}
