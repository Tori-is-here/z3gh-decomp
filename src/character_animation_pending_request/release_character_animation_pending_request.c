#include "character_animation_state.h"

#include <stdint.h>

extern void func_00145710(void *request_state);

/* Target 0x001E3C50. Release the request record only while its signed count
 * is positive, then clear that count. */
void release_character_animation_pending_request(void *character_state)
{
    uint8_t *state = character_state;
    if (*((const int32_t *)(state + 0x1a94u)) > 0) {
        func_00145710(state + 0x1a90u);
        *((int32_t *)(0x1a94u + state)) = 0;
    }
}
