#include "m2c_prelude.h"

typedef struct Selection {
    s32 count;
    s32 actions[1];
} Selection;

typedef struct Menu {
    u8 unknown_00[0x20];
    s32 cost;
    u8 unknown_24[0x98];
    Selection selection;
} Menu;

typedef struct Action {
    u8 unknown_00[8];
    u8 cost;
    u8 unknown_09[0x1F];
} Action;

typedef struct Work {
    u8 unknown_00[0x30];
    s32 message;
} Work;

extern Action g_character_action_metadata_records[];
extern Work *g_mode_reset_word_004284C8;
extern s32 func_002B8D60(Menu *, s32);
extern s32 func_002B82E0(Menu *);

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

static inline s32 is_cost(Menu *menu, s32 last)
{
    Selection *selection = &menu->selection;
    s32 total = 0;
    s32 i;
    for (i = 0; i < selection->count; i++) {
        if (i > last)
            break;
        total += g_character_action_metadata_records[selection->actions[i]].cost & 7;
    }
    return total == menu->cost;
}

static inline s32 selected_action(Menu *menu)
{
    s32 i;
    s32 total;
    s32 j;
    Selection *selection = &menu->selection;
    for (i = 0; i < selection->count; i++) {
        Selection *list = &menu->selection;
        total = 0;
        for (j = 0; j < selection->count; j++) {
            if (j > i)
                break;
            total += g_character_action_metadata_records[list->actions[j]].cost & 7;
        }
        if (menu->cost == total)
            return selection->actions[i];
    }
    return -1;
}

static inline s32 append_action(Menu *menu, s32 action)
{
    Selection *selection = &menu->selection;
    switch (func_002B8D60(menu, action)) {
    case 0:
        selection->actions[selection->count++] = action;
        menu->cost += g_character_action_metadata_records[action].cost & 7;
        if (menu->cost > 7)
            menu->cost = 7;
        return 1;
    case 1:
        g_mode_reset_word_004284C8->message = 0;
        break;
    case 2:
        g_mode_reset_word_004284C8->message = 1;
        break;
    case 3:
        g_mode_reset_word_004284C8->message = 2;
        break;
    }
    return 0;
}

/* Puts an action into the list at the chosen place, or gives the reason why it can not. */
s32 func_002B86B0(Menu *menu, s32 action)
{
    Selection *selection = &menu->selection;
    s32 carried;
    s32 other;
    s32 i;
    switch (func_002B8D60(menu, action)) {
    case 0:
        if (selected_action(menu) == action)
            return 1;
        if (func_002B82E0(menu) == 0)
            break;
        if (selection->count > 0) {
            carried = -1;
            for (i = 0; i < selection->count; i++) {
                if (carried > 0) {
                    other = selection->actions[i];
                    selection->actions[i] = carried;
                    carried = other;
                }
                if (is_cost(menu, i)) {
                    carried = selection->actions[i];
                    selection->actions[i] = action;
                    menu->cost = cost_through(menu, i);
                }
            }
            selection->count++;
            if (carried > 0) {
                selection->actions[i] = carried;
            } else {
                selection->actions[i] = action;
                menu->cost = cost_through(menu, i);
            }
            return 1;
        }
        return append_action(menu, action);
    case 1:
        g_mode_reset_word_004284C8->message = 0;
        break;
    case 2:
        g_mode_reset_word_004284C8->message = 1;
        break;
    case 3:
        g_mode_reset_word_004284C8->message = 2;
        break;
    }
    return 0;
}
