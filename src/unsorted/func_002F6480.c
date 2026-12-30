#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct CallbackTask CallbackTask;
typedef struct {
    s8 selector;
    s8 flags[7];
    s32 time;
} SceneSelection;
typedef struct {
    u8 pad00[8];
    void *dialog;
    u8 pad0c[0x45];
    u8 reload;
    u8 pad52[6];
    s8 flags[7];
    u8 selector;
    s32 time;
    s32 remaining;
} SceneState;
typedef void (*SceneTick)(CallbackTask *);
struct CallbackTask {
    u8 pad00[0x1c];
    SceneTick tick;
    u8 pad20[0x10];
    SceneState *state;
};

extern s64 func_001F32D0(s32);
extern void func_001F3600(s32, s32);
extern void func_001F3620(s32, s32);
extern s8 func_00282AE0(void *);
extern s8 func_00282AF0(void *);
extern s16 func_00282B20(void *);
extern s32 func_00282B30(void *, SceneSelection *);
extern void func_00282B60(void *);
extern void func_0029F5B0(s32);
extern void func_002B01A0(s32, u8 *);
extern void func_002BD7D0(u64, u8);
extern void func_002F60E0(SceneState *);
extern void func_002F6470(CallbackTask *);
extern const s32 *D_0040E980[];
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern s8 D_0046A5D6[];
extern u8 D_0049C020[];
extern s8 D_004C6F10[];
extern s16 D_0057E7F0[];

static inline s32 remaining_frames(s8 kind, u8 index, s32 value)
{
    s32 full;
    if (kind == 0x26) return 0;
    full = D_0040E980[kind][index];
    return full == 0 ? 0 : (s32)((u32)full - (u32)value);
}

void func_002F6480(CallbackTask *task)
{
    SceneSelection selection;
    SceneState *state;
    s8 *src;
    u16 flags;
    s32 kind;
    s8 index;
    s32 remaining;
    s32 value;
    s32 id;
    state = task->state;
    func_00282B30(state->dialog, &selection);
    kind = func_00282B20(state->dialog);
    state->selector = selection.selector;
    src = selection.flags;
    state->flags[0] = src[0];
    state->flags[1] = src[1];
    state->flags[2] = src[2];
    state->flags[3] = src[3];
    state->flags[4] = src[4];
    state->flags[5] = src[5];
    state->flags[6] = src[6];
    state->time = selection.time;
    index = state->selector;
    value = state->time;
    {
        u8 n = index;
        remaining = remaining_frames(kind, n, value);
    }
    state->remaining = remaining;
    func_002F60E0(state);
    if (func_00282AF0(state->dialog) == 4 && D_0058664E[D_0046A5D6[0] * 0x5C] & 0x1000) {
        func_00282B60(state->dialog);
        func_001F3620(6, 0);
        func_001F3600(10, 0);
        set_task_callback(task, func_002F6470);
        return;
    }
    if (func_00282AE0(state->dialog) == 1) {
        id = D_0057E7F0[0];
        func_0029F5B0(id);
        D_004C6F10[0] = id;
        if (state->reload != 0) {
            func_002B01A0(id, D_0049C020 + ((s16)id) * 0x1210 + 0x80);
        } else if (func_001F32D0(id) == 0) {
            func_002B01A0(id, D_0049C020 + ((s16)id) * 0x1210 + 0x80);
        }
        func_001F3620(8, 0);
        func_001F3600(-1, 0);
        set_task_callback(task, func_002F6470);
    }
}
