#include <stdint.h>

#include "character_render_resource_refresh.h"
#include "render_data_context.h"

/* Target 0x001CA4E0. Refresh each active character render record and copy its
 * resource-record selector into the paired signed halfword field. */
void refresh_active_character_render_resource_states(void)
{
    volatile uint8_t *render_base = g_render_data_base;
    int32_t index = 0;
    int32_t active_count = ((volatile int32_t *)(render_base + 0x10000u))[-7610];
    volatile uint8_t *part;
    part = render_base + 0x830u;
    for (; index < active_count; ++index) {
        volatile uint8_t *resource_record;
        refresh_character_render_resource_state((void *)(part + index * 0x2030));
        *((volatile int16_t *)(part + index * 0x2030 + 0x13a6u)) = index;
        resource_record = (volatile uint8_t *)(*((volatile uint32_t *)(part + index * 0x2030 + 0x1cf4u)));
        *((volatile int16_t *)(part + index * 0x2030 + 0x13a4u)) =
            *((volatile int16_t *)(resource_record + 0x1au));
        active_count = ((volatile int32_t *)(g_render_data_base + 0x10000u))[-7610];
    }
}
