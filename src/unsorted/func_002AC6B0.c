#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Selection {
    s8 character;
    s8 character_copy;
    s8 costume;
    s8 unknown_03;
    s8 level;
    s8 stats[7];
    s32 stage;
    s32 remaining;
    s32 unknown_14;
    s32 capsules[7];
} Selection;

typedef struct Settings {
    u8 unknown_0000[0x11E1];
    s8 character;
    s8 unknown_11E2;
    s8 costume;
    u8 unknown_11E4[3];
    s8 level;
    s8 stats[7];
    u8 unknown_11EF;
    s16 capsules[7];
    u8 unknown_11FE[2];
    s32 stage;
} Settings;

typedef struct Request {
    u8 unknown_00[0x10];
    s32 kind;
    s32 unknown_14;
    u8 unknown_18[0x18];
} Request;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
} Task;

extern Settings *D_0055ECC4[];
extern s8 D_004C6F10[];
extern const s32 *D_0040E980[];
extern s32 D_00428488;
extern void func_002C56F0(Selection *, s32);
extern void func_002C56A0(s32, s32);
extern void func_002C7BD0(Request *);
extern void begin_fade_decrement(s32, s32);
extern void func_002AC820(void);

static inline s32 get_remaining(Settings *settings, s32 level)
{
    return D_0040E980[settings->character][settings->level + level - 1] - settings->stage;
}

void func_002AC6B0(Task *task)
{
    Settings *settings = D_0055ECC4[0];
    Selection selection;
    Request request;
    s32 i;

    selection.character = D_004C6F10[0];
    selection.character_copy = settings->character;
    selection.costume = settings->costume;
    selection.unknown_03 = settings->unknown_11E2;
    selection.level = settings->level;
    for (i = 0; i < 7; i++)
        selection.stats[i] = settings->stats[i];
    selection.stage = settings->stage;
    selection.remaining = get_remaining(settings, D_00428488);
    selection.unknown_14 = 0;
    for (i = 0; i < 7; i++)
        selection.capsules[i] = settings->capsules[i];
    func_002C56F0(&selection, 1);
    func_002C56A0(0x3000, 0x80000);
    request.kind = 2;
    request.unknown_14 = 0;
    func_002C7BD0(&request);
    begin_fade_decrement(-1, 0);
    task->callback = checked_callback(func_002AC820);
}
