#include "m2c_prelude.h"

extern s16 D_00422B30[];
extern s16 D_0040E480[];
extern char D_00426260[];

typedef struct Task {
    u8 unknown_00[0x30];
    s32 number;
} Task;

typedef struct Slot {
    Task *task;
    s32 unknown_4;
} Slot;

typedef struct Entry {
    void *file;
    void *work;
    u8 unknown_08[4];
    s32 state;
    s32 player;
    u8 unknown_14[4];
    s32 number;
    s32 character;
    u8 unknown_20[0xC];
    s32 option;
    u8 unknown_30[0x1C];
    u8 buffer[0x70];
    u8 unknown_BC[0x110];
} Entry;

typedef struct Data {
    u8 unknown_00[0x18];
    Slot slots[2];
    u8 unknown_28[0x10];
    s32 parent;
    u8 unknown_3C[4];
    s32 is_special;
    Entry entries[2];
} Data;

extern Data *g_mode_reset_word_004284C8;
extern s32 sprintf_00127DD8(char *, const char *, ...);
extern Task *register_tcb(void *, s32, s32, s32, s32, char *);
extern void func_002BBF00(void *);
extern void *memset(void *, s32, u32);
extern void release_file_request(void *, s32);
extern void release_file_work_reference(void *);
extern void *queue_file_read_by_id(s32, s32, s32);

static inline Slot *get_slot(s32 side)
{
    return &g_mode_reset_word_004284C8->slots[side];
}

static inline s32 get_file_id(Entry *entry, s32 character)
{
    if (entry->player == 0 && g_mode_reset_word_004284C8->is_special)
        return 0xA67;
    return D_0040E480[character];
}

static inline void set_entry(Entry *entry, s32 player, s32 number, s32 character, s32 option)
{
    entry->state = 0;
    entry->character = character;
    entry->player = player;
    entry->number = number;
    entry->option = option;
    memset(entry->buffer, 0, 0x70);
}

/* Starts loading a character for one side: picks the files for the costume and starts the loading task. */
void func_002BC660(s32 player, s32 number, s32 kind, s32 option)
{
    u32 character;
    s32 changed;
    char name[24];
    s32 *file;
    s32 side;
    Task *task;
    s32 id;
    Entry *entry;
    s32 files[2];
    Slot *slot;
    s32 parent;
    character = D_00422B30[kind];
    side = player >> 1;
    slot = get_slot(side);
    sprintf_00127DD8(name, D_00426260, number);
    parent = g_mode_reset_word_004284C8->parent;
    slot->task = register_tcb(func_002BBF00, 0, parent, 0x200, 0x400, name);
    task = ((Slot *)(s32)slot)->task;
    task->number = side;
    entry = &g_mode_reset_word_004284C8->entries[task->number];
    if (entry->character != character)
        changed = 1;
    else
        changed = 0;
    set_entry(entry, player, number, character, option);
    id = get_file_id(entry, character);
    file = files;
    *file = id;
    if (changed) {
        if (entry->file != NULL) {
            release_file_request(entry->file, 0);
            entry->file = NULL;
        }
        if (entry->work != NULL) {
            release_file_work_reference(entry->work);
            entry->work = NULL;
        }
    }
    if (entry->file == NULL)
        entry->file = queue_file_read_by_id(*file | 0x10000, 0, 1);
}
