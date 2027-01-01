#include "m2c_prelude.h"

typedef struct Actions {
    s32 list[7];
} Actions;

typedef struct Selection {
    s32 count;
    Actions actions;
} Selection;

typedef struct Menu {
    u8 unknown_00[0x20];
    s32 cost;
    u8 unknown_24[8];
    u8 *owned;
    u8 unknown_30[0x8C];
    Selection selection;
} Menu;

typedef struct Action {
    s64 users;
    u8 cost;
    u8 group;
    u8 unknown_0A[6];
    u16 required[2];
    u8 unknown_14[0x14];
} Action;

extern Action g_character_action_metadata_records[];
extern s32 func_002B82E0(Menu *);

static inline s32 get_selected_action(Selection *selection, Menu *menu)
{
    s32 i;
    for (i = 0; i < selection->count; i++) {
        s32 total = 0;
        s32 j;
        for (j = 0; j < selection->count; j++) {
            if (j > i)
                break;
            total += g_character_action_metadata_records[selection->actions.list[j]].cost & 7;
        }
        if (menu->cost == total)
            return selection->actions.list[i];
    }
    return -1;
}

static inline s32 is_too_expensive(Selection *selection, s32 number)
{
    s32 result = 0;
    s32 total = g_character_action_metadata_records[number].cost & 7;
    s32 i;
    for (i = 0; i < 7; i++) {
        if (selection->actions.list[i] > 0) {
            total += g_character_action_metadata_records[selection->actions.list[i]].cost & 7;
            if (total > 7) {
                result = 1;
                break;
            }
        }
    }
    return result;
}

static inline s32 is_limit_reached(Menu *menu, Selection *selection, Action *action, s32 number)
{
    s32 owned = menu->owned[number];
    s32 result = 0;
    s32 count = 0;
    s32 group = action->group;
    s32 i;
    for (i = 0; i < 7; i++) {
        if (selection->actions.list[i] > 0) {
            if (selection->actions.list[i] == number) {
                count++;
                if (count >= (action->cost >> 4 & 7)) {
                    result = 1;
                    break;
                }
                if (owned == 1) {
                    result = 1;
                    break;
                }
            }
        }
        if (group != 0 && group == g_character_action_metadata_records[selection->actions.list[i]].group) {
            result = 1;
            break;
        }
    }
    return result;
}

/* Checks whether an action can be added to the selection: 0 when it can, otherwise the reason (1 limit, 2 too
 * expensive, 3 requirement missing). */
s32 func_002B8D60(Menu *menu, s32 number)
{
    Selection *selection = &menu->selection;
    Action *action = &g_character_action_metadata_records[number];
    s32 selected = get_selected_action(selection, menu);
    Selection saved = *selection;
    s32 result = 0;
    s32 cost = menu->cost;
    if (selected > 0) {
        if (func_002B82E0(menu) == 0)
            result = 3;
    }
    if (result == 0) {
        if (is_too_expensive(selection, number))
            result = 2;
    }
    if (result == 0) {
        s32 missing = 0;
        s32 i;
        for (i = 0; i < 2; i++) {
            if (action->required[i] > 0) {
                s32 j;
                missing = 1;
                for (j = 0; j < 7; j++) {
                    if (selection->actions.list[j] == action->required[i]) {
                        missing = 0;
                        break;
                    }
                }
                if (missing)
                    break;
            }
        }
        if (missing)
            result = 3;
    }
    if (result == 0) {
        if (is_limit_reached(menu, selection, action, number))
            result = 1;
    }
    selection->count = saved.count;
    selection->actions = saved.actions;
    menu->cost = cost;
    return result;
}
