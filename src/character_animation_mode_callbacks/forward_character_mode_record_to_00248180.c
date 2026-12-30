#include "character_animation_context.h"

#include <stdint.h>

extern void FUN_old_00209530(void *task_record);
extern void func_00244F20(uint32_t character_id, int32_t selector);
extern void func_002457E0(uint32_t character_id, int32_t selector);
extern void *FUN_old_00241600(uint32_t character_id);
extern void func_00217620(int32_t signed_value, int32_t selector);
extern void func_002461D0(uint32_t character_id, int32_t value);
extern void func_002462C0(uint32_t character_id, int32_t value);

void update_character_runtime_record_from_mode_record(const void *record);


void forward_character_mode_record_to_00248180(const void *record)
{
    const uint8_t *request = (const uint8_t *)record;
    uint32_t character_id = *(const uint32_t *)(const void *)(request + 0x20u);
    int32_t value = *(const int32_t *)(const void *)(request + 0x24u);
    func_002462C0(character_id, value);
}

void set_character_runtime_record_value_and_complete(const void *record);


void forward_character_mode_record_to_00247F70(const void *record);


void forward_character_mode_record_id_to_241500_selector_2(const void *record);


void forward_character_mode_record_id_to_241500_selector_3(const void *record);


void forward_character_mode_record_halfword_to_00247E70(const void *record);
