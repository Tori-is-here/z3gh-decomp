#include "m2c_prelude.h"

typedef struct Task Task;
typedef void (*TaskCallback)(Task *);

typedef struct Name {
    s32 words[3];
} Name;

typedef struct Save {
    u8 unknown_000[0x38];
    s64 unlocked;
    u8 unknown_040[0x218];
    Name names[38];
    s8 costumes[38];
} Save;

typedef struct Work {
    u8 is_open;
    s8 unknown_01;
    s8 unknown_02;
    s8 is_random;
    s8 character;
    s8 costume;
    u8 flags;
    u8 index;
    u8 unknown_08;
    s8 count;
    u8 kind;
    u8 unknown_0B;
    u8 level;
    u8 option;
    u8 unknown_0E[2];
    s64 available;
    s64 shown;
    u64 allowed;
    void *ring;
    s32 unknown_2C;
    s32 unknown_30;
    u8 unknown_34[0x28];
    f32 value;
    f32 goal;
    f32 step;
    u8 unknown_68[4];
    Name name;
    Save *save;
    u8 unknown_7C[4];
} Work;

struct Task {
    u8 unknown_00[0x30];
    Work *work;
};

typedef struct SaveSlot {
    u8 unknown_000[0x10];
    u8 save[0xBB0];
} SaveSlot;

typedef struct Selection {
    s32 unknown_00;
    s16 characters[2];
    s16 portraits[2];
    s8 costumes[2];
    u8 unknown_0E[4];
    u8 levels[2];
    u8 options[2];
} Selection;

extern SaveSlot D_00578830[];
extern Selection D_00543C20;
extern s8 D_004283B4;
extern s8 D_0046A5B1[], D_0046A5CC[], D_0046A659[];
extern s64 D_0046A5B8[];
extern s16 D_00422B80[];
extern const char D_00422C90[], D_00422CA0[];
extern Task *register_tcb(TaskCallback, TaskCallback, u32, u32, u32, const char *);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset(void *, s32, u32);
extern void *memcpy(void *, const void *, u32);
extern void func_00282110(Task *);
extern void func_002F3170(Save *, s32, s32, s32);
extern void func_0027F2A0(s32);
extern void func_00304180(void *, s64);
extern void func_00304560(s16, f32, f32);
extern void func_00286260(s16, f32, f32);
extern void func_002BE9D0(s16, f32, f32);
extern s8 func_002822F0(u8, s32);
extern void func_00288140(u16);
extern void func_002ECCC0(void);
extern void func_0031C430(void);
extern void func_002BD930(void);

static inline s32 is_limited(u8 kind)
{
    s32 limited = 0;

    if (kind == 1 || (kind == 7 && D_0046A659[0] == 0))
        limited = 1;
    return limited;
}

static inline void count_available(Work *work)
{
    s64 available;
    s32 count = 0;
    s32 i;

    available = work->available;
    for (i = 0; i < 39; i++) {
        if (available & ((s64)1 << i))
            count++;
    }
    work->count = count;
}

static inline void set_character(Work *work, u8 character, u8 costume)
{
    work->is_open = 1;
    work->unknown_02 = -1;
    work->unknown_01 = 0;
    work->is_random = character == 38;
    work->character = (work->available & ((s64)1 << character)) ? character : 0;
    work->costume = character == 38 ? 0 : costume;
}

static inline void start_slide(Work *work)
{
    func_00304560(work->index, 1.0f, 1.0f);
    func_00286260(work->index, 1.0f, 1.0f);
    func_002BE9D0(work->index, 1.0f, 1.0f);
}

static inline void store_selection(Work *work)
{
    Selection *selection = &D_00543C20;
    s16 player = work->index;

    D_00543C20.characters[player] = work->character;
    selection->portraits[player] = work->is_random ? 38 : work->character;
    selection->costumes[player] = work->costume;
    selection->levels[player] = work->level;
    selection->options[player] = work->option;
}

static inline void load_name(Work *work)
{
    if (work->character != 38)
        memcpy(&work->name, &work->save->names[work->character], sizeof(Name));
}

Task *func_00283360(u8 kind, u8 flags, u8 unknown, s8 slot, u8 character, u8 costume, u8 level, u8 option)
{
    Work *work;
    s64 available = 0;
    Task *task = register_tcb(func_00282110, NULL, 0x2800, 8, 2, D_00422C90);
    s64 unlocked;
    s32 i;

    work = task->work = allocate_pool_block(sizeof(Work), 0, D_00422CA0, 376);
    memset(work, 0, sizeof(Work));
    work->index = (flags & 1) != 0;
    if (slot != -1)
        work->save = (Save *)D_00578830[slot].save;
    else
        work->save = (Save *)D_00578830[work->index].save;
    if (kind == 6)
        func_002F3170(work->save, D_0046A5B1[0], D_0046A5CC[0], D_004283B4);
    else
        func_002F3170(work->save, D_0046A5B1[0], D_0046A5CC[0], work->index);
    unlocked = work->save->unlocked;
    func_0027F2A0(0);
    if (flags & 0x80) {
        unlocked |= D_0046A5B8[0];
        func_0027F2A0(1);
    }
    for (i = 0; i < 44; i++) {
        if ((unlocked & ((s64)1 << i)) && D_00422B80[i] != -1)
            available |= (s64)1 << D_00422B80[i];
    }
    work->allowed = 0xFFFFFFFFFFFFFFFF;
    if (is_limited(kind))
        work->allowed &= 0x400023C9D;
    switch (kind) {
    case 2:
    case 3:
    case 4:
        available |= (s64)0x40 << 32;
        break;
    }
    work->available = available & work->allowed;
    work->shown = available & work->allowed;
    count_available(work);
    func_0027F2A0(1);
    func_00304180(work->ring, work->available);
    set_character(work, character, costume);
    work->level = level;
    work->option = option;
    work->flags = flags;
    work->kind = kind;
    work->unknown_08 = unknown;
    work->unknown_2C = 0;
    work->unknown_30 = 0;
    work->value = 1.0f;
    work->goal = 1.0f;
    work->step = 0.0f;
    start_slide(work);
    store_selection(work);
    work->save->costumes[work->character] = work->costume = func_002822F0(work->index, 0);
    switch (work->kind) {
    case 2:
    case 3:
    case 4:
        func_00288140(work->index == 0 ? 1 : 2);
        break;
    case 5:
        load_name(work);
        func_002ECCC0();
        break;
    case 1:
        load_name(work);
        break;
    case 7:
        load_name(work);
        func_0031C430();
        break;
    }
    func_002BD930();
    return task;
}
