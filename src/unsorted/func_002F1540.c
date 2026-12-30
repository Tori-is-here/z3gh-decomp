#include "m2c_prelude.h"

M2C_UNK func_001F3620();
M2C_UNK begin_fade_increment_and_set_ready();

void func_002F1540(void *arg0) {
    func_001F3620(2, 0);
    begin_fade_increment_and_set_ready(0xA, 0);
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
}
