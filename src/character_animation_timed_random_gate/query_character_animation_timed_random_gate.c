#include <stdint.h>

#include "character_animation_controller_state.h"
#include "character_animation_state.h"
#include "character_animation_timed_random_gate.h"
#include "character_script_runtime.h"

extern uint32_t advance_pseudorandom_state(int32_t step_count);

/* Target 0x00234EA0 (2004 release). Returns one when an active timer expires. */
int32_t update_character_animation_timed_random_gate(void *character_state);

/* Target 0x001E96E0. */
int32_t query_character_animation_timed_random_gate(void *character_state)
{
    short new_var2;
    if (*((const int8_t *)(((const uint8_t *)character_state) + 0x1ff8)) < 2) {
        return 0;
    }
    new_var2 = g_character_script_runtime_context_pointer_00428160->script_input_mode_code_07e2;
    switch (new_var2) {
    case 3:
        if (((char)g_character_script_runtime_context_pointer_00428160->unknown_byte_89b7) != 3)
            return 0;
        break;
    }

    return update_character_animation_timed_random_gate(character_state);
}
