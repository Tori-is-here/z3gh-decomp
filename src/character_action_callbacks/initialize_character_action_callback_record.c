#include "character_action_callbacks.h"
#include "character_animation_state.h"
#include "character_pair_link.h"
#include <stdint.h>

extern void func_001B2B00(void);
extern void func_001B27F0(void);
extern uint8_t *D_00428160;
extern void (*const D_00421D80[])();

void initialize_character_action_callback_record(uint32_t *record)
{
    record[2] = *((uint32_t *)(D_00428160 + 0x828));
    record[3] = 0;
    record[4] = (uintptr_t)(&func_001B2B00);
    record[5] = (uintptr_t)(&func_001B27F0);
    D_00421D80[0]();
    D_00428160[0x8AF8] = 1;
    record_character_animation_status_event(8, (void *)record[0]);
}
