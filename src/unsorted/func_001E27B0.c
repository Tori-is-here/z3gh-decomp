#include "m2c_prelude.h"

typedef struct Step { s16 action; s16 unknown_02, unknown_04; s8 kind; u8 unknown_07[13]; } Step;
typedef struct Sequence { u8 unknown_00[0xD4]; Step steps[8]; } Sequence;
typedef struct Action { u8 unknown_00[0xE]; u8 slots; u8 cost; u8 unknown_10[0x18]; } Action;
extern Action g_character_action_metadata_records[];
extern s32 apply_character_animation_distance_delta(u8 *, f32, s32);
#define CURRENT (*(s32 *)(character + 0xBA4))
#define STEPS ((*(Sequence **)(character + 0x1CF8))->steps)
s32 func_001E27B0(u8 *character)
{
    s32 next;
    s32 limit;
    s32 offset = CURRENT * 0x14;
    s32 current = offset + *(s32 *)(character + 0x1CF8);

    if (*(s8 *)((u8 *)current + 0xDA) == 6)
        return 0;
    next = CURRENT + 1;
    if (next >= 8)
        return 0;
    if (*(s8 *)((u8 *)current + 0xEE) == 0)
        return 0;
    if (*(s8 *)((u8 *)current + 0xEE) == 8)
        return 0;
    for (; next < 8; next++) {
        Step *step = &STEPS[next];
        Action *action;
        if (!*(s8 *)(character + next + 0x1FDC)) {
            next--;
            break;
        }
        action = &g_character_action_metadata_records[step->action];
        if (!(action->slots & (u8)(1 << CURRENT))) {
            next--;
            break;
        }
        if (!apply_character_animation_distance_delta(character, action->cost * 100, 2)) {
            next--;
            break;
        }
        if (step->kind == 6)
            break;
        if (step[1].kind == 0)
            break;
        if (step[1].kind == 7)
            break;
        if (step[1].kind == 8)
            break;
        if (next == 7)
            break;
    }
    limit = *(s16 *)(*(u8 **)(character + 0x1CF4) + 0x18);
    if (next > limit)
        next = limit;
    return CURRENT < next ? next : 0;
}
