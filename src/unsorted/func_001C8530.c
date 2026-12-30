#include "m2c_prelude.h"
typedef struct Event { u8 unknown_00[8]; s32 flags; s16 button, unknown_0E, number; s16 distance; s16 mask; } Event;
extern u8 *g_render_data_base;
extern s32 apply_character_animation_distance_delta(void *, s32, f32);
extern s32 test_character_animation_event_condition(void *, s32, s32);
extern s32 gate_character_animation_event_action(void *, s32);
extern s32 func_001DE880(void *);
extern s32 func_001DE870(void *);
extern s32 func_001E2620(void *);
extern s32 func_001E2480(void *);
extern s32 func_001E2300(void *);
extern s32 func_001E27B0(void *);
static inline s32 render_flag(s32 flag)
{
    u8 *render = g_render_data_base;
    return render ? *(s32 *)(render + 0x8AE8) & flag : 0;
}
s32 func_001C8530(s32 player, Event *event)
{
    s32 flags = event->flags;
    u8 *character = g_render_data_base + player * 0x2030 + 0x830;
    if (flags & 2) {
        s32 result = gate_character_animation_event_action(character, event->number);
        if (result != 2)
            return result;
    }
    if (flags & 0x10) {
        if (event->mask != func_001DE880(character))
            return 0;
    }
    if (flags & 0x40) {
        if (!func_001E2620(character))
            return 1;
    }
    if (flags & 0x80) {
        if (!func_001E2480(character))
            return 1;
    }
    if (flags & 0x100) {
        if (!func_001E2300(character))
            return 1;
    }
    if (flags & 8) {
        if (render_flag(0x200))
            return 1;
    }
    if (flags & 0x800)
        return 0;
    if (flags & 0x1000) {
        if (!(event->mask & (u8)(1 << func_001DE870(character))))
            return 0;
    }
    switch (flags & 0x407) {
    case 1:
        if (!apply_character_animation_distance_delta(character, 2, event->distance))
            return 1;
        break;
    case 2:
        if (!test_character_animation_event_condition(character, event->number, 2))
            return 1;
        break;
    case 4:
        if (!func_001E27B0(character))
            return 1;
        break;
    case 0x400:
        if (render_flag(0x80))
            return 1;
        if (*(s8 *)(character + 0x2010))
            return 1;
        break;
    }
    return 2;
}
