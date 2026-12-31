#include "m2c_prelude.h"

typedef struct Action {
    s64 users;
    u8 kind : 3;
    u8 unknown_08 : 5;
    u8 unknown_09;
    u8 page : 2;
    u8 unknown_0A : 6;
    u8 unknown_0B[0x1D];
} Action;
typedef struct Page {
    s32 first;
    s32 cursor;
    s16 actions[9];
    s16 count;
} Page;
typedef struct Menu {
    u8 unknown_00[0x1C];
    s32 character;
    u8 unknown_20[4];
    s32 page;
    u8 unknown_28[4];
    u8 *owned;
    u8 unknown_30[0x1C];
    Page pages[1];
} Menu;
extern Action g_character_action_metadata_records[];

void func_002B90D0(Menu *menu, s32 number)
{
    s32 i;
    s32 count;
    s32 position;
    Action *action = &g_character_action_metadata_records[1];
    s64 user;
    u8 *owned;
    Page *list;
    s32 page;

    if (number > 0)
        menu->page = g_character_action_metadata_records[number].page;
    page = menu->page;
    user = (s64)1 << menu->character;
    list = &menu->pages[page];
    owned = menu->owned + 1;
    position = 0;
    count = 0;
    for (i = 1; i < 0x253; i++, action++, owned++) {
        if (i == number)
            position = count;
        if ((action->users & user) && action->page == page && action->kind != 0 && *owned > 0)
            count++;
    }
    list->count = count;
    if (count < 9) {
        list->first = 0;
        list->cursor = position;
    } else if (position - list->first < 9) {
        list->cursor = position - list->first;
    } else {
        if (position + 9 < count) {
            list->first = position;
            list->cursor = 0;
        } else {
            list->first = count - 9;
            list->cursor = list->first - position;
        }
    }
}
