#include "m2c_prelude.h"
typedef void (*Callback)(void *);
typedef struct Archive { u8 unknown_00[4]; s8 entry_count; u8 unknown_05[3]; s32 entries_offset; s32 commands_offset; } Archive;
typedef struct Entry { s32 commands_offset; s32 duration; } Entry;
typedef struct Block { u8 unknown_00[0x50]; Archive *archive; } Block;
typedef struct FileRequest { s32 unknown_00; s16 state; u8 unknown_06[0x3A]; Block *data; } FileRequest;
typedef struct Task { u8 unknown_00[0x1C]; Callback next; } Task;
typedef struct Work {
    u8 unknown_00[8];
    Task *task;
    s32 unknown_0C;
    s32 mode;
    s32 index;
    void *file;
    Archive *archive;
    s32 entry_count;
    u8 *entries;
    u8 *commands;
    Entry *entry;
    s32 duration;
    s32 *command;
    void *request;
    u8 unknown_3C[0x98];
    s32 unknown_D4;
} Work;
extern Work *D_00428480;
extern s16 D_004960B4[];
extern void release_file_request(FileRequest *, s32);
extern void func_002A7E50(s32, s32, s32, s32);
extern void func_002A7E30(s32);
extern void *queue_file_read_by_id(s32, u8 *, s32);
extern void func_002AD510(void *);
extern void func_002AE120(void *);
static inline Callback check_callback(Callback callback)
{
    return callback == 0 ? 0 : callback;
}
static inline void set_next(Task *task, Callback callback)
{
    task->next = check_callback(callback);
}
static inline s32 is_skipped(void)
{
    s32 result = 0;

    if (D_00428480->mode == 1)
        result = 1;
    return result;
}
static inline s32 add(s32 left, s32 right)
{
    return left + right;
}
static inline void select_entry(Work *work, s32 index)
{
    work->entry_count = work->archive->entry_count;
    if (work->entry_count <= index)
        index = 0;
    work->entries = (u8 *)work->archive + work->archive->entries_offset;
    work->commands = (u8 *)work->archive + work->archive->commands_offset;
    work->entry = (Entry *)(work->entries + index * 8);
    work->duration = ((Entry *)add(index * 8, (s32)work->entries))->duration;
    work->command = (s32 *)(work->commands + work->entry->commands_offset);
}
void func_002AE1B0(Task *task)
{
    Work *work = D_00428480;
    FileRequest *file = work->file;

    if (file->state != 3)
        return;
    work->file = file->data;
    work->archive = file->data->archive;
    select_entry(work, work->index & 0x7FFF);
    file->data = 0;
    release_file_request(file, 0);
    func_002A7E50(work->command[0], work->command[1], work->command[2], work->command[3]);
    func_002A7E30(D_004960B4[0]);
    work->command += 4;
    if (is_skipped() == 0) {
        work->command += 2;
        if (work->command[0] == 0)
            return;
        work->request = queue_file_read_by_id(work->command[0], 0, 1);
        set_next(work->task, func_002AE120);
    } else {
        work->command -= 1;
        work->unknown_D4 = 0;
        set_next(task, func_002AD510);
    }
}
