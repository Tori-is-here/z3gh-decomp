#include "character_script_query_actions.h"

#include "character_animation_state.h"
#include "character_animation_selector_count.h"
#include "character_health_delta.h"
#include "character_render_selector_query.h"
#include "character_render_slot_status.h"
#include "character_script_runtime.h"
#include "collision_height_query.h"

/* Target 0x001CECB0. Argument 0 is the character-state index. */
uint32_t query_character_collision_height_difference(uint64_t unused_action_state, ScriptVmContext *context)
{
    const uint32_t *arguments = (const uint32_t *)((uintptr_t)context->registers[0][11]);
    void *character_state =
        (void *)((uintptr_t)
                     g_character_script_runtime_context_pointer_00428160->state_by_controller[arguments[0]]);
    const uint8_t *state = (const uint8_t *)character_state;
    float collision_height;
    (void)unused_action_state;
    collision_height = query_collision_height(*((const float *)((const void *)(state + 0x650u))),
                                              *((const float *)((const void *)(state + 0x658u))), 0);
    *((float *)((void *)(((uint8_t *)context) + 0x40u))) =
        *((const float *)((const void *)(state + 0x44u))) - collision_height;
    return 1;
}

/* Target 0x001CEDA0. Argument 0 is the character-state index. */
uint32_t update_and_store_character_forward_vector(
    uint64_t unused_action_state, ScriptVmContext *context);

/* Target 0x001CF060. Arguments are signed health amount, character index. */
uint32_t apply_negative_character_health_delta_action(
    uint64_t unused_action_state, ScriptVmContext *context);

/* Target 0x001CE080 (2004 release). Arguments are signed health amount, flags, state index. */
uint32_t apply_character_health_delta_with_action_gates(
    uint64_t unused_action_state, ScriptVmContext *context);

/* Target 0x001CE110 (2004 release). Select the current character's render-resource value;
 * a special metadata selector may suppress its signed-byte fallback. */
uint32_t query_character_render_resource_value_action(
    uint64_t unused_action_state, ScriptVmContext *context);

/* Target 0x001D06E0. Store the selected character slot's readiness/status
 * value in VM word 0. */
uint32_t query_character_render_slot_status_action(
    uint64_t unused_action_state, ScriptVmContext *context);
