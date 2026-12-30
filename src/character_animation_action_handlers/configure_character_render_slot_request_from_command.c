#include "character_animation_action_handlers.h"
#include "character_animation_condition.h"
#include "character_animation_value_delta.h"
#include "character_animation_value_clamp.h"

#include "character_animation_state.h"
#include "character_render_component_requests.h"
#include "character_resource_component_binding.h"
#include "render_state_helpers.h"
#include "character_script_runtime.h"
#include "render_data_context.h"

#include <stddef.h>
#include <stdint.h>

typedef char CharacterAnimationAction_argument_words_at_2c[
    (offsetof(CharacterAnimationActionCommandContext,
              argument_words_address) == 0x2c) ? 1 : -1];

/* Target 0x001C8860 (2004 release). Return the new slot context or the slot's pending file
 * request; the script action only triggers the request and ignores the value. */
extern void set_character_animation_state_mode(void *character_state, int8_t mode);
extern void func_001E2500(void *character_state, int32_t selector_a,
                         int32_t selector_b);
extern void refresh_character_animation_binding_if_ready(void *character_state);
extern void reset_character_animation_event_state(void *character_state,
                                                   int32_t reset_mode);
extern void func_001DE180(void *character_state, int32_t completion_mode);
extern void func_0023AD90(int32_t callback_index, const void *arguments);
extern uint32_t apply_character_animation_distance_delta(
    float amount, void *character_state, uint32_t flags);

/* Target 0x001D0070. The first ABI argument is unused. Command words 0 and 1
 * select the transform flags and character state, respectively. */
int32_t set_character_animation_transform_flags_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001D0000. Apply constraint selection 2 to the chosen character
 * and its linked state, then turn its heading toward the linked direction. */
int32_t apply_character_animation_constraint_mode_2_and_heading(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001D0470. Preserve the character's selected render slot while
 * releasing the other render contexts and their component requests. */
int32_t release_unselected_character_render_contexts_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001D04B0. Release the selected render slot and its component
 * request, keeping the command's first word as the preserved slot index. */
int32_t release_character_render_slot_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001D04F0. Refresh the selected slot's request, then bind its
 * resource mappings using the opposite controller's character state. */
int32_t refresh_character_render_slot_for_peer_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001D0610. Start loading or resolve the selected render slot. */
int32_t request_character_render_slot_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001D0580. Configure one slot from its selected metadata and the
 * two command values, then ask the slot helper to queue any pending file read. */
int32_t
configure_character_render_slot_request_from_command(void *unused,
                                                     CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = command_context->argument_words_address;
    const uint32_t slot_index = arguments[2];
    uint8_t *character_state =
        g_character_script_runtime_context_pointer_00428160->state_by_controller[arguments[3]];
    const uint32_t slot_metadata_offset = slot_index * 0x14u;
    const uint32_t metadata_table_address = *((volatile uint32_t *)(character_state + 0x1cf8u));
    const int16_t selected_meta_index =
        *((volatile int16_t *)(slot_metadata_offset + metadata_table_address + 0xd6u));
    create_character_render_slot_resource_context(character_state, slot_index, selected_meta_index,
                                                  arguments[1], arguments[0]);
    queue_character_render_slot_component_file_request_if_idle(character_state, slot_index);
    return 1;
}

/* Target 0x001D0730. Set the shared condition flag, then dispatch mode 3
 * when enabled or mode 4 when disabled for controller zero. */
int32_t set_character_animation_condition_mode_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001D07D0. Set the shared character index, check condition mode 2,
 * then record animation status event 7 for controller zero. */
int32_t set_character_animation_condition_index_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001D0830. Set render-feature bit 2 when command word 0 is zero;
 * clear it for any nonzero command value. */
int32_t set_render_feature_bit_2_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001CF0C0. Convert command word 0 to float and pass it with the
 * selected character state and command word 1 to the shared value updater. */
int32_t apply_character_animation_value_delta_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001CE820. Reset the animation value, derive its category, and
 * return the script-action success value. */
int32_t reset_character_animation_value_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001CE780. Dispatch the shared character pair through callback 6. */
int32_t dispatch_current_character_pair_through_callback_6(void);

/* Target 0x001CE720. Apply the two command values to the selected character. */
int32_t configure_character_animation_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001CE8D0. Reset animation event state, then clear its mode state. */
int32_t reset_character_animation_event_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001CE930. Run completion mode 1 on the selected character. */
int32_t complete_character_animation_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);

/* Target 0x001CF010. Apply the negated command distance to the selected character. */
int32_t apply_negative_animation_distance_from_command(
    void *unused, CharacterAnimationActionCommandContext *command_context);
