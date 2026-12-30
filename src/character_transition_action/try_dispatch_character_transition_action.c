#include "character_action_dispatch.h"
#include "character_animation_state.h"
#include "render_data_context.h"

#include <stdint.h>

typedef void (*CharacterTransitionTaskCallback)(void *arguments);

typedef struct CharacterTransitionTaskArguments {
    void *character;
    void *animation_context;
    uint32_t transition_state;
    int32_t pending_count;
    CharacterTransitionTaskCallback accepted_callback;
    CharacterTransitionTaskCallback rejected_callback;
} CharacterTransitionTaskArguments;

extern void func_001B2B00(void *arguments);
extern void func_001B27F0(void *arguments);

/* Target 0x001C4DA0. The meaning of the record fields and the two callbacks
 * remains unresolved; their order and widths follow the target stack writes. */
int32_t try_dispatch_character_transition_action(void *character)
{
    uint8_t *const character_bytes = character;
    const int32_t pending_count = *((int32_t *)(character_bytes + 0x1ac4u));
    CharacterTransitionTaskArguments arguments;
    volatile uint8_t *const render_data = g_render_data_base;
    if (pending_count > 0 && *((volatile int16_t *)(render_data + 0x8984u)) == 0 &&
        !(*((volatile float *)(character_bytes + 0x18a0u)) <= 120.0f) &&
        *((volatile int8_t *)(render_data + 0x8af2u)) == 0 &&
        *((volatile uint32_t *)(character_bytes + 0x1350u)) !=
            *((volatile uint32_t *)(render_data + 0x8940u))) {
        arguments.character = character;
        arguments.pending_count = pending_count;
        arguments.animation_context = *((void **)(character_bytes + 0x1354u));
        arguments.transition_state = *((volatile uint32_t *)(character_bytes + 0x1ac0u));
        arguments.accepted_callback = func_001B2B00;
        arguments.rejected_callback = func_001B27F0;
        dispatch_character_action_callback(4, &arguments);
        if (*((volatile int16_t *)(render_data + 0x8988u)) >= 0) {
            *((volatile int32_t *)(((uint8_t *)character) + 0x1ac4u)) = 0;
            return 1;
        }
    }
    if (character) {
        return 0;
    } else {
        return 0;
    }
}
