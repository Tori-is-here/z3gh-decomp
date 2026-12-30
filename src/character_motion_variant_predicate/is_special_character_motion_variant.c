#include <stdint.h>

#include "character_motion_response.h"

/* Target 0x001D8B30. Returns one for character motion variants 14, 15, and
 * 17, and zero for every other 32-bit value at state offset 0xB9C. */
int32_t is_special_character_motion_variant(const void *character_state)
{
    const int32_t variant = *((const int32_t *)(((const uint8_t *)character_state) + 0xB9Cu));
    if (variant == 0xE || variant == 0xF || variant == 0x11) {
        return 1;
    }
    return 0;
}
