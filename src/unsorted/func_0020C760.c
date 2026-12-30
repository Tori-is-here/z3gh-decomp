#include "m2c_prelude.h"

M2C_UNK func_0020C750();

s32 func_0020C760(u8 *arg0) {
    if (*arg0 == 0x21) {
        return 0;
    }
    func_0020C750();
    *arg0 = 0x21;
    return 1;
}
