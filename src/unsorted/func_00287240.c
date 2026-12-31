#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Entries {
    u8 unknown_00[0x44];
    s16 levels[1][7];
} Entries;

typedef struct Menu {
    u8 unknown_00[4];
    s8 entry;
    u8 unknown_05[0x23];
    void *resource;
    u8 unknown_2C[0x4C];
    Entries *entries;
} Menu;

typedef struct Work {
    u8 unknown_00[2];
    s8 state;
    u8 unknown_03;
    s8 second;
    u8 unknown_05[0xB];
    Menu *menu;
} Work;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Work *work;
} Task;

extern void func_002866E0(Work *);
extern s32 func_002BC250(s32);
extern void func_002BC280(s32, s32 *);
extern void func_00304320(void *);
extern void func_00287360(void);

static inline void set_levels(Menu *menu, s32 *levels)
{
    s32 entry = menu->entry;
    s32 i;

    for (i = 0; i < 7; i++)
        menu->entries->levels[entry][i] = levels[i];
}

void func_00287240(Task *task)
{
    Work *work = task->work;
    Menu *menu = work->menu;
    s32 number;
    s32 values[8];

    func_002866E0(work);
    number = work->second ? 2 : 1;
    if (func_002BC250(number) != 9)
        return;
    func_002BC280(number, values);
    func_00304320(menu->resource);
    set_levels(menu, &values[1]);
    work->state = 2;
    task->callback = checked_callback(func_00287360);
}
