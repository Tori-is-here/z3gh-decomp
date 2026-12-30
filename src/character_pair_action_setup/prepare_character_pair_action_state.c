#include "character_action_callbacks.h"
#include <stdint.h>
#include <string.h>

extern void func_001AA3A0(int32_t selector, const void *parameters);
extern void func_001AD910(void *record);
extern void func_001B25E0(float first, float second, int32_t third);
extern void dispatch_character_state_action(void *character, int32_t action);
extern void add_character_status_property_value(void *character, int32_t mode, int32_t enabled);
extern void set_collision_state_bit_0(void);
extern void func_0021A570(int32_t dispatch_index, const void *request_record);
extern void func_0022AA80(int32_t event_code, const void *event_record);

void prepare_character_pair_action_state(const uint32_t pair[2])
{
    uint32_t script_parameters[20];
    uint32_t request_record[12];
    int32_t event_record[4];
    uint8_t *character_a = (uint8_t *)(uintptr_t)pair[0];
    uint8_t *character_b = (uint8_t *)(uintptr_t)pair[1];

    func_001B25E0(0.55f, 0.015f, 0);
    set_collision_state_bit_0();
    *(uint32_t *)(character_a + 0xB70) = 0xEA;
    *(uint16_t *)(character_a + 0xCB4) = 1;
    *(uint16_t *)(character_a + 0xCB6) = 0;
    dispatch_character_state_action(character_a, 0x0F);
    dispatch_character_state_action(character_b, 0x1C);
    func_001AD910(character_a + 0x1360);
    func_001AD910(character_b + 0x1360);
    memset(script_parameters, 0, sizeof(script_parameters));
    script_parameters[8] = 0;
    script_parameters[9] = 0;
    func_001AA3A0(1, script_parameters);
    request_record[3] = 2;
    func_0021A570(0x0C, request_record);
    event_record[0] = -1;
    event_record[1] = 0;
    func_0022AA80(0x2E, event_record);
    add_character_status_property_value(character_a, 0x0D, 1);
}
