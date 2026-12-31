#include "m2c_prelude.h"

typedef struct {
    u8 unknown00[8];
    u8 cost;
    u8 unknown09[0x1F];
} Record;

typedef struct {
    s32 count;
    s32 ids[7];
} SkillList;

typedef struct {
    u8 unknown00[0x20];
    s32 position;
    u8 unknown24[0xC];
    s32 barred[7];
    u8 unknown4C[0x70];
    SkillList list;
} Menu;

typedef struct {
    u8 unknown00[0x30];
    s32 message;
} Scene;

extern Record g_character_action_metadata_records[];
extern Scene *g_mode_reset_word_004284C8;
extern s32 func_002B8190(Menu *, s32);

static inline s32 get_cost(s32 id)
{
    return g_character_action_metadata_records[id].cost & 7;
}

static inline s32 get_position(Menu *menu, s32 index)
{
    SkillList *list = &menu->list;
    s32 total = 0;
    s32 i;
    for (i = 0; i < list->count; i++) {
        if (i > index)
            break;
        total += get_cost(list->ids[i]);
    }
    return total;
}

static inline s32 get_selected(Menu *menu)
{
    s32 i;
    s32 position;
    s32 j;
    SkillList *list = &menu->list;
    for (i = 0; i < list->count; i++) {
        SkillList *ids = &menu->list;
        position = 0;
        for (j = 0; j < ids->count; j++) {
            if (j > i)
                break;
            position += get_cost(ids->ids[j]);
        }
        if (menu->position == position)
            return list->ids[i];
    }
    return -1;
}

static inline s32 is_allowed(Menu *menu, s32 id)
{
    s32 i;
    for (i = 0; i < 7; i++) {
        if (menu->barred[i] <= 0)
            break;
        if (menu->barred[i] == id)
            return 0;
    }
    return 1;
}

static inline void clear_rest(SkillList *list, s32 index)
{
    for (; index < 7; index++)
        list->ids[index] = -1;
}

static inline void compact_list(SkillList *list)
{
    s32 count = 0;
    s32 i;
    for (i = 0; i < 7; i++) {
        if (list->ids[i] > 0) {
            list->ids[count] = list->ids[i];
            count++;
            if (count == list->count) {
                clear_rest(list, count);
                return;
            }
        }
    }
}

static inline void move_position(Menu *menu, SkillList *list, s32 index)
{
    s32 i;
    s32 j;
    menu->position = 0;
    for (i = 0; i <= index; i++) {
        if (list->ids[i] > 0)
            menu->position += get_cost(list->ids[i]);
    }
    menu->position++;
    for (j = index + 1; j < 7; j++) {
        if (list->ids[j] > 0) {
            menu->position--;
            menu->position += get_cost(list->ids[j]);
            break;
        }
    }
}

/* Takes the chosen skill out of the list and moves the cursor to the next one. */
s32 func_002B82E0(Menu *menu)
{
    s32 id = get_selected(menu);
    SkillList *list;
    s32 i;
    if (id <= 0)
        return 0;
    list = &menu->list;
    if (!is_allowed(menu, id)) {
        g_mode_reset_word_004284C8->message = 4;
        return 0;
    }
    for (i = 0; i < list->count; i++) {
        if (menu->position == get_position(menu, i)) {
            if (func_002B8190(menu, i) == 0)
                break;
            move_position(menu, list, i);
            compact_list(list);
            return 1;
        }
    }
    return 0;
}
