#include "m2c_prelude.h"

M2C_UNK register_character_meta_control_transition();

void register_character_meta_control_transition_for_character(u8 *p) {
    register_character_meta_control_transition(p + 0x650);
}
