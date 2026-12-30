#include "m2c_prelude.h"

M2C_UNK func_002C7CC0();
M2C_UNK clear_mode_runtime_word_002966F0();
M2C_UNK clear_mode_runtime_word_002A0CD0();
M2C_UNK memset_00125858();
extern u8 D_0055EC10[];

void func_0029F1D0(void) {
    memset_00125858(&D_0055EC10, 0, 0xE30);
    clear_mode_runtime_word_002A0CD0();
    clear_mode_runtime_word_002966F0();
    func_002C7CC0();
}
