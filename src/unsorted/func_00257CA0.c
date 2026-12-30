#include "m2c_prelude.h"

M2C_UNK set_collision_state_word_001FC990();

s32 func_00257CA0(void *arg1, void *arg2) {
    set_collision_state_word_001FC990(*M2C_FIELD(arg2, s32 **, 0x2C));
    return 1;
}
