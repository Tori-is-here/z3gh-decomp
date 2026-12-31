#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Task Task;

typedef struct Item {
    s32 id;
    s32 unknown_04;
    s32 time;
    s32 delay;
    s32 unknown_10;
    s32 length;
    u8 unknown_18[0x18];
} Item;

typedef struct Group {
    s32 id;
    s32 unknown_04;
    s32 time;
    s32 unknown_0C;
    s32 values[8];
} Group;

typedef struct Resource {
    u8 unknown_00[0x1C];
    s32 *records;
} Resource;

typedef struct Work {
    u8 unknown_000[0x18];
    Task *task;
    u8 unknown_01C[8];
    Resource *resource;
    u8 unknown_028[0x2C];
    s32 mode;
    u8 unknown_058[0x38];
    Item items[8];
    Group group;
    Item last;
} Work;

typedef struct State {
    s32 step;
    s32 unknown_04;
    s32 mode;
    s32 next;
} State;

struct Task {
    u8 unknown_00[0x30];
    State state;
};

extern Work *D_0042838C;
extern void *memset(void *, s32, u32);
extern void func_0026F510(Task *);
extern void func_0026F2E0(Task *);
extern void func_0026F080(Task *);

static inline void set_item(s32 index, s32 id)
{
    Item *item = &D_0042838C->items[index];

    item->id = id;
    item->time = 0;
}

static inline void set_third(void)
{
    Item *item = &D_0042838C->items[2];

    item->id = 66;
    item->unknown_10 = 0;
    item->time = 0;
}

static inline void set_timed(s32 id)
{
    Item *item = &D_0042838C->items[3];

    item->id = id;
    item->time = 0;
    item->length = 1000;
}

static inline void set_fifth(void)
{
    Item *item = &D_0042838C->items[4];

    item->id = 12;
    item->delay = 0;
    item->time = 0;
}

static inline void set_sixth(void)
{
    Item *item = &D_0042838C->items[5];

    item->id = 97;
    item->time = 0;
    item->unknown_10 = -1;
}

static inline void set_group(void)
{
    Group *group = &D_0042838C->group;

    group->id = 55;
    group->time = 0;
    memset(group->values, 0, 0x20);
    group->values[D_0042838C->mode] = 57;
}

static inline void set_last(void)
{
    Item *item = &D_0042838C->last;

    item->id = 0;
    item->time = 0;
    item->unknown_10 = 0;
}

void func_002716E0(void)
{
    Task *task = D_0042838C->task;
    State *state = &task->state;

    switch (D_0042838C->mode) {
    case 0:
        set_item(0, 2);
        set_item(1, 12);
        set_third();
        set_group();
        set_timed(10);
        set_item(6, 13);
        set_item(7, 19);
        set_last();
        set_task_callback(task, func_0026F510);
        break;
    case 1:
        set_timed(10);
        set_fifth();
        set_sixth();
        set_item(0, 2);
        set_item(1, 12);
        set_third();
        set_group();
        set_item(6, 13);
        set_item(7, 19);
        set_last();
        set_task_callback(task, func_0026F2E0);
        break;
    case 2:
        state->step = 0;
        set_task_callback(task, func_0026F080);
        break;
    }
}
