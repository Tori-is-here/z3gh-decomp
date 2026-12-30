#include <stdint.h>

#include "render_data_context.h"

/* Target 0x001C8F30. */
uint32_t get_character_slot_word_0x2710(int32_t slot_index);

/* Target 0x001C8F60. */
uint32_t get_character_slot_word_0x270c(int32_t slot_index);

/* Target 0x001C8F90. Return slot +0x2528 followed by the target's +0x24. */
uint32_t get_character_slot_resource_address_plus_0x24(int32_t slot_index)
{
    volatile uint8_t *slot = g_render_data_base + ((uint32_t)slot_index) * 0x2030u;
    uint32_t resource_address = *((volatile uint32_t *)((void *)(slot + 0x2528u)));
    return resource_address + 0x24u;
}
