#include "m2c_prelude.h"
typedef struct Selection { s32 count; s32 actions[1]; } Selection;
typedef struct Menu { u8 unknown_00[0x20]; s32 cost; u8 unknown_24[0x98]; Selection selection; } Menu;
typedef struct Action { u8 unknown_00[8]; u8 cost; u8 unknown_09[0x1F]; } Action;
extern Action g_character_action_metadata_records[];
static inline s32 cost_through(Menu *menu, s32 last)
{
    Selection *selection = &menu->selection;
    s32 total = 0;
    s32 i;

    for (i = 0; i < selection->count; i++) {
        if (i > last)
            break;
        total += g_character_action_metadata_records[selection->actions[i]].cost & 7;
    }
    return total;
}
static inline s32 selected_action(Menu *menu, Selection *selection)
{
    s32 i;

    for (i = 0; i < selection->count; i++) {
        s32 total = 0;
        s32 j;

        for (j = 0; j < selection->count; j++) {
            if (j > i)
                break;
            total += g_character_action_metadata_records[selection->actions[j]].cost & 7;
        }
        if (menu->cost == total)
            return selection->actions[i];
    }
    return -1;
}
s32 func_002B8AA0(Menu *menu)
{
    Selection *selection;
    s32 next;
    s32 total;
    s32 i;

    selection = &menu->selection;
    if (selection->count == 0)
        return 0;
    if (selected_action(menu, selection) <= 0)
        return 0;
    next = 0;
    cost_through(menu, 0);
    total = 0;
    for (i = 0; i < selection->count; i++) {
        total += g_character_action_metadata_records[selection->actions[i]].cost & 7;
        if (total == menu->cost) {
            next = i + 1;
            break;
        }
    }
    if (next < selection->count) {
        menu->cost = cost_through(menu, next);
        return 1;
    }
    if (next == selection->count && total < 7) {
        menu->cost++;
        return 1;
    }
    return 0;
}
