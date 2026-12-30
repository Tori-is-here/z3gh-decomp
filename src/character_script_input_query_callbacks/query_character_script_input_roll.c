#include <stdint.h>

#include "character_script_input_evaluator.h"
#include "character_script_input_query_callbacks.h"
#include "character_script_runtime.h"
#include "animation_hyper_mask_lookup.h"

extern uint32_t advance_pseudorandom_state(int32_t step_count);

/* Target 0x001E9440. */
int32_t query_character_script_input_low_mask(void *character_state);

/* Target 0x001E94F0. */
int32_t query_character_script_input_roll(void *character_state)
{
    CharacterScriptInputRollRequest request;
    if (g_character_script_runtime_context_pointer_00428160->fade_transition_gate == 0 ||
        *((const int16_t *)(((const uint8_t *)character_state) + 0x1ad0)) == 0)
        return 0;
    if (g_character_script_runtime_context_pointer_00428160->script_input_mode_code_07e2 == 3 &&
        ((int8_t)g_character_script_runtime_context_pointer_00428160->unknown_byte_89b7) != 3)
        return 0;
    request.query_counter = *((const int16_t *)(((const uint8_t *)character_state) + 0x1ad2));
    request.state_value = *((const int16_t *)(((const uint8_t *)character_state) + 0x1ad4));
    return evaluate_character_script_input_roll(character_state, &request);
}

/* Target 0x001E89B0 (2004 release). The observed gate paths all return zero. */
int32_t query_character_script_input_disabled_a(void *character_state);

/* Target 0x001E89F0 (2004 release). The observed gate paths all return zero. */
int32_t query_character_script_input_disabled_b(void *character_state);

/* Target 0x001E9160. The range evaluator at 0x00233850 (2004 release) remains separate. */
int32_t query_character_script_input_range(void *character_state);

/* Target 0x001E9250. */
int32_t query_character_script_input_mask_with_mode_override(
    void *character_state,
    int16_t requested_mask);
