#include <stdint.h>

#include "animation_hyper_mask_lookup.h"
#include "character_animation_controller_state.h"
#include "character_animation_mode_random_gate.h"
#include "character_animation_state.h"
#include "character_script_runtime.h"

extern uint32_t advance_pseudorandom_state(int32_t step_count);
extern int32_t ee_cvt_word_from_float(float value);

extern int32_t shift_left_i32_with_wrap(int32_t value, uint32_t shift);

extern uint32_t animation_mode_probability_threshold(
    uint32_t descriptor_weight, int32_t scale);

/* Target 0x002350A0 (2004 release). selector_mode is 0, 1, or 2 at observed call sites. */
int32_t roll_character_animation_mode_gate(
    void *character_state, int32_t selector_mode);

/* Target 0x001E9750. */
int32_t query_character_animation_mode_gate(
    void *character_state, int32_t selector_mode);

/* Target 0x00235480 (2004 release). Probability gate for the linked-character query. */
int32_t roll_linked_character_animation_gate(void *character_state);

/* Target 0x001E9820. Runtime-mode and hyper-mask wrapper. */
int32_t query_linked_character_animation_gate(void *character_state);

/* Target 0x00239530. Selects one descriptor rate and applies a stage scale. */
int32_t roll_character_animation_mode_rate_gate(void *character_state);

/* Target 0x001E98C0. Mode and character-state gates around the rate roll. */
int32_t query_character_animation_mode_rate_gate(void *character_state)
{
    const uint8_t *character = (const uint8_t *)character_state;
    int new_var2;
    const void *new_var;
    CharacterScriptRuntimeContext *runtime_context;
    int16_t runtime_mode;
    if (*((const int8_t *)((const void *)(character + 0x1ff8))) < 2) {
        return 0;
    }
    new_var = (const void *)(character + 0x2013);
    runtime_context = g_character_script_runtime_context_pointer_00428160;
    runtime_mode = runtime_context->script_input_mode_code_07e2;
    switch (runtime_mode) {
    case 3:
        if (((char)runtime_context->unknown_byte_89b7) != 3)
            return 0;
        break;

    case 4:
        return 0;
    }

    new_var2 = *((const int8_t *)(character + 0x2013));
    if (new_var2 > 2 - 1) {
        return 0;
    }
    return roll_character_animation_mode_rate_gate(character_state);
}

/* Target 0x00239600. Returns the side code after a mode-dependent random gate. */
int32_t classify_character_relative_side(void *character_state);

/* Target 0x001E8FC0 (2004 release). Applies runtime flags/mode gates to the side query. */
int32_t query_character_relative_side(void *character_state);
