#include "m2c_prelude.h"

M2C_UNK register_format_dispatch_handler();
extern M2C_UNK func_002AFE10[];
extern M2C_UNK func_002AFE20[];
extern M2C_UNK D_00426208[];
extern M2C_UNK D_00426210[];

void func_002AFE30(void) {
    register_format_dispatch_handler(&(*D_00426208), &(*func_002AFE20));
    register_format_dispatch_handler(&(*D_00426210), &(*func_002AFE10));
}
