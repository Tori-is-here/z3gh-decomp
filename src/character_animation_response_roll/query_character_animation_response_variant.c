#include <stdint.h>

#include "character_animation_controller_state.h"
#include "character_animation_response_roll.h"
#include "character_script_runtime.h"

extern uint32_t advance_pseudorandom_state(int32_t step_count);

/* Target 0x00238C00. The returned 0/1/2 meaning is not yet established. */
int32_t roll_character_animation_response_variant(void *character_state);

/* Target 0x001E9670. */
int32_t query_character_animation_response_variant(void *character_state)
{
    int16_t new_var;
    if (*((const int8_t *)(((const uint8_t *)character_state) + 0x1ff8)) < 2) {
        return 0;
    }
    new_var = g_character_script_runtime_context_pointer_00428160->script_input_mode_code_07e2;
    switch (new_var) {
    case 3:
        if (((char)g_character_script_runtime_context_pointer_00428160->unknown_byte_89b7) != 3)
            return 0;
        break;
    }

    if (0) {
        return 0;
    }
    return roll_character_animation_response_variant(character_state);
}
