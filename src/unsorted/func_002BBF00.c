#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct File { u8 unknown_00[0x50]; s32 address; } File;
typedef struct Request { u8 unknown_00[4]; s16 state; u8 unknown_06[0x3A]; File *file; } Request;
typedef struct Slot { Request *request; File *file; s32 data; s32 step; u8 unknown_10[0x1BC]; } Slot;
typedef struct Mode { u8 unknown_00[0x2C]; s32 is_ready; u8 unknown_30[0x14]; Slot slots[1]; } Mode;
typedef struct Task { u8 unknown_00[0x1C]; void *callback; u8 unknown_20[0x10]; s32 index; } Task;
extern Mode *g_mode_reset_word_004284C8;
extern void func_002BBD80();
extern void release_file_request(Request *, s32);
void func_002BBF00(Task *task)
{
    Slot *slot;
    if (g_mode_reset_word_004284C8->is_ready != 1)
        return;
    slot = &g_mode_reset_word_004284C8->slots[task->index];
    if (slot->request->state != 3)
        return;
    slot->file = slot->request->file;
    slot->request->file = 0;
    release_file_request(slot->request, 0);
    slot->request = 0;
    slot->data = slot->file->address;
    switch (slot->step) {
    case 0:
        slot->step = 1;
        break;
    case 2:
        slot->step = 3;
        break;
    }
    set_task_callback(task, func_002BBD80);
}
