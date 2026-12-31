#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct {
    s16 year;
    s16 month;
    s16 day;
    s16 hour;
} Date;

typedef struct {
    s8 text[32];
} Name;

typedef struct {
    Date created;
    Date modified;
    s32 size;
    u16 flags;
    u16 unknown16;
    s32 unknown18;
    s32 unknown1C;
    Name name;
} Entry;

typedef struct {
    s32 is_formatted;
    s32 free;
    u8 unknown08[0x38];
} Card;

extern Entry *func_0028E230(Entry *, s32, void *);
extern void func_0028DFB0(s32);
extern s32 func_0031F3C0(s32, s32, s32);
extern void func_002941C0(), func_002941B0(), func_00294200(), func_0028E330();
extern Entry D_0055EA80[];
extern Entry D_0055EA40;
extern Card D_00586584[];
extern s32 g_card_status, g_card_result;
extern s32 D_004283D8[2];
extern s32 D_004283EC, D_004283F4, D_004283F8;
extern TaskCallback D_00428444;

static inline void finish(void *task)
{
    func_0028DFB0(-1);
    set_task_callback(task, func_002941C0);
    D_00428444 = func_002941B0;
    D_004283F8 = 1;
}

static inline void retry(void *task, s32 message)
{
    func_0028DFB0(message);
    set_task_callback(task, func_00294200);
    D_00428444 = func_0028E330;
    D_004283F4 = 1;
}

static inline void copy_entry(Entry *target, Entry *source)
{
    target->created = source->created;
    target->modified = source->modified;
    target->size = source->size;
    target->flags = source->flags;
    target->unknown16 = source->unknown16;
    target->unknown18 = source->unknown18;
    target->unknown1C = source->unknown1C;
    target->name = source->name;
}

static inline s32 get_free_blocks(s32 count)
{
    s32 blocks = 107;
    s32 i;
    Entry *entries = D_0055EA80;

    for (i = 0; i < count; i++) {
        blocks -= (u32)(entries[i].size + 0x3FF) >> 10;
        if (entries[i].flags & 0x20)
            blocks--;
    }
    return blocks;
}

void func_0028E5B0(void *task)
{
    Entry *entry;
    s32 blocks;

    switch (g_card_status) {
    case 2:
    case 3:
        break;
    default:
        return;
    }
    entry = func_0028E230(D_0055EA80, g_card_result, 0);
    switch (g_card_result) {
    case -2:
        D_004283D8[D_004283EC] = 5;
        finish(task);
        return;
    case -6:
    case -5:
    case -4:
    case -1:
    case 0:
        break;
    case -3:
    default:
        if (g_card_result < 0) {
            D_004283D8[D_004283EC] = 1;
            retry(task, 5);
            return;
        }
        break;
    }
    if (D_00586584[D_004283EC].is_formatted == 0) {
        D_004283D8[D_004283EC] = 5;
        finish(task);
        return;
    }
    if (entry != 0) {
        copy_entry(&D_0055EA40, entry);
        finish(task);
        return;
    }
    D_004283D8[D_004283EC] = 5;
    blocks = get_free_blocks(g_card_result);
    if (D_00586584[D_004283EC].free >= blocks) {
        finish(task);
    } else {
        func_0031F3C0(D_004283EC, 0, 0);
        retry(task, 16);
    }
}
