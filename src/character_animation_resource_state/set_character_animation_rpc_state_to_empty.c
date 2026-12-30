#include <stdint.h>

#include "character_animation_state.h"
#include "character_audio_resource_request.h"
#include "render_data_context.h"

extern void func_00145710(void *request_state);
extern void func_001EA470(int32_t event_mode, int32_t event_value,
                         int32_t flags, void *output_record,
                         float lower_bound, float upper_bound);

/* Target 0x001DA8F0. Release the embedded request state when it is active. */
void release_character_animation_rpc_state_if_active(void *character_state);


/* Target 0x001DA930. Route encoded values at or above 1000 to the request
 * record embedded in the character. */
void configure_character_animation_event(
    void *object, int32_t event_mode, int32_t event_value);


/* Target 0x001DA970. Mark all four request-state words as empty. */
void set_character_animation_rpc_state_to_empty(void *character_state)
{
    uint8_t *const state = (uint8_t *)character_state;
    *(uint32_t *)(void *)(state + 0x1aa0u) = UINT32_MAX;
    *(uint32_t *)(void *)(state + 0x1aa4u) = UINT32_MAX;
    *(uint32_t *)(void *)(state + 0x1aa8u) = UINT32_MAX;
    *(uint32_t *)(void *)(state + 0x1aacu) = UINT32_MAX;
}

/* Target 0x001DA990. Reset animation tracks and selected resource state. */
void reset_character_animation_record_resources(
    void *character_state, int32_t release_render_resource);
