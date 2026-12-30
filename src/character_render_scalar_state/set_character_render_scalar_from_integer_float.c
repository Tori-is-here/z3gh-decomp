#include "character_render_scalar_state.h"

#include <stdint.h>

/* Target 0x001D9EE0. Store the observed -1.0f sentinel at +0x1860. */
void set_character_render_scalar_disabled(void *character_state);


/* Target 0x001D9EF0. Truncate the float at +0xC58 to a signed integer, then
 * convert that integer back to float before storing it at +0x1860. */
void set_character_render_scalar_from_integer_float(
    void *character_state)
{
    uint8_t *const state = (uint8_t *)character_state;
    const float source = *(float *)(void *)(state + 0xc58u);

    *(float *)(void *)(state + 0x1864u) = (float)(int32_t)source;
}
