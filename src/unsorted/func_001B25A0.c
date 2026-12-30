#include "m2c_prelude.h"

M2C_UNK register_format_dispatch_handler();
extern M2C_UNK func_001AE120[];
extern M2C_UNK func_001AE1F0[];
extern M2C_UNK D_0041FA90[];
extern M2C_UNK D_0041FA98[];

void func_001B25A0(void) {
    register_format_dispatch_handler(&(*D_0041FA90), &(*func_001AE1F0));
    register_format_dispatch_handler(&(*D_0041FA98), &(*func_001AE120));
}
