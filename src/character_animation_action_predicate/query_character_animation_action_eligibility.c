#include <stdint.h>

#include "character_animation_action_predicate.h"
#include "character_script_runtime.h"

extern void *func_001EAB70(void);

/* Target 0x00238AF0. */
int32_t is_character_animation_action_eligible(void *character_state);

/* Target 0x001E9590. */
int32_t query_character_animation_action_eligibility(void *character_state)
{
    int16_t new_var;
    const int8_t animation_enable = *((const int8_t *)(((const uint8_t *)character_state) + 0x1ff8));
    if (animation_enable < 2) {
        return 0;
    }
    new_var = g_character_script_runtime_context_pointer_00428160->script_input_mode_code_07e2;
    switch (new_var) {
    case 3:
        if (((char)g_character_script_runtime_context_pointer_00428160->unknown_byte_89b7) != 3)
            return 0;
        break;
    }

    return is_character_animation_action_eligible(character_state);
}
