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

void func_002B9320(Menu *menu)
{
    Action *action = &g_character_action_metadata_records[1];
    u8 *owned = menu->owned + 1;
    s64 user = (s64)1 << menu->character;
    s32 page = menu->page;
    Page *list = &menu->pages[page];
    s16 *actions = list->actions;
    s32 i;
    s32 skipped = 0;
    s32 count = 0;

    for (i = 1; i < 0x253; i++, action++, owned++) {
        if ((action->users & user) && action->page == page && action->kind != 0 && *owned > 0) {
            if (skipped < list->first) {
                skipped++;
                continue;
            }
            if (count < 9)
                actions[count] = i;
            count++;
        }
    }
    list->count = list->first + count;
    for (; count < 9; count++)
        actions[count] = -1;
}
