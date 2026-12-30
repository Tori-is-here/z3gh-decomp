#include "m2c_prelude.h"

M2C_UNK begin_fade_increment_with_callbacks();
extern void func_001F3610();

void func_001F3600(s32 arg0, s32 arg1) {
    begin_fade_increment_with_callbacks(arg0, &func_001F3610, arg1);
}
