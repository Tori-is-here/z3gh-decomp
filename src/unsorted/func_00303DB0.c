#include "m2c_prelude.h"

typedef struct Setting {
    s8 a, b, c, d, e, f, g, h;
    s32 flags;
} Setting;

typedef struct ItemList {
    s16 count;
    s16 items[7];
} ItemList;

typedef struct Selection {
    s8 character;
    s8 costume;
    Setting setting;
    ItemList list;
} Selection;

typedef struct Items {
    s16 items[7];
} Items;

typedef struct Work {
    u8 unknown_000[0x44];
    Items items[38];
    Setting settings[38];
    u8 costumes[0x780];
    Selection selection;
} Work;

typedef struct Request {
    u8 unknown_0[2];
    s8 character;
} Request;

typedef struct Task {
    u8 unknown_00[0x24];
    Work *work;
    Request *request;
} Task;

static inline Setting *get_setting(Work *work, s32 character)
{
    return &work->settings[character];
}

/* Copies the choices of the selected character and counts its skills. */
void func_00303DB0(Task *task)
{
    Work *work = task->work;
    s8 character = task->request->character;
    ItemList *list;
    s32 i;

    work->selection.character = character;
    work->selection.costume = work->costumes[character];
    work->selection.setting.a = get_setting(work, character)->a;
    work->selection.setting.b = get_setting(work, character)->b;
    work->selection.setting.c = get_setting(work, character)->c;
    work->selection.setting.d = get_setting(work, character)->d;
    work->selection.setting.e = get_setting(work, character)->e;
    work->selection.setting.f = get_setting(work, character)->f;
    work->selection.setting.g = get_setting(work, character)->g;
    work->selection.setting.h = get_setting(work, character)->h;
    work->selection.setting.flags = get_setting(work, character)->flags;
    work->selection.list.count = 0;
    list = &work->selection.list;
    for (i = 0; i < 7; i++) {
        if ((list->items[i] = work->items[character].items[i]) != 0)
            list->count++;
    }
}
