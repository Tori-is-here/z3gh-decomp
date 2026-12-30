#ifndef DBZ3_CHARACTER_ANIMATION_META_CONTROL_H
#define DBZ3_CHARACTER_ANIMATION_META_CONTROL_H

#include <stdint.h>

void register_character_meta_control_transition(void *animation_state,
                                                int32_t target_meta_index);
void func_001E2AD0(
    void *character_state, int32_t target_meta_index);

#endif
