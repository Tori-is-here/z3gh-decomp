#include "character_animation_state.h"
#include <stdint.h>
typedef struct { uint8_t *p; int32_t v; } TransitionMsg;
extern void func_0024B710(int32_t result, TransitionMsg event);
extern int32_t query_character_animation_action_eligibility(void *character_state);
extern void func_00145710(void *request_record);
extern void func_001EA470(uint32_t, int32_t, uint32_t, void *, float, float);
void update_character_animation_transition_status(void *character_state)
{
    int32_t selector = 0;
    uint8_t *state = character_state;
    int32_t current_status = *((int32_t *)(state + 0x1CF0));
    if (current_status < 0) {
        return;
    }
    if (*((int8_t *)(state + 0x2013))) {
        TransitionMsg a;
        uint8_t *t;
        a.p = state;
        a.v = 7;
        func_0024B710(-1, a);
        *((int32_t *)(state + 0x1864)) = 0xBF800000;
        t = state + 0x1AA0;
        if (*((int32_t *)(state + 0x1AA4)) > 0) {
            func_00145710(t);
            *((int32_t *)(t + 4)) = 0;
        }
        *((int32_t *)(state + 0x1CF0)) = -1;
        return;
    }
    if (*((int16_t *)(state + 0x13A4)) > -1) {
        if (*((int32_t *)(state + 0x13B4)) < current_status)
            selector = 1;
    } else {
        selector = query_character_animation_action_eligibility(character_state);
    }
    if (selector) {
        TransitionMsg b;
        uint8_t *t;
        b.p = state;
        b.v = 6;
        func_0024B710(-1, b);
        *((int32_t *)(state + 0x1864)) = 0xBF800000;
        t = state + 0x1AA0;
        if (*((int32_t *)(state + 0x1AA4)) > 0) {
            func_00145710(t);
            *((int32_t *)(t + 4)) = 0;
        }
        *((int32_t *)(state + 0x1CF0)) = -1;
    } else {
        if (*((int32_t *)(state + 0x1CFC)) == 0x20) {
            func_001EA470(*((uint32_t *)(state + 0x1350)) + 2, 0x33, 0, state + 0x1AA0, 85.0f, 1.0f);
        }
    }
}
