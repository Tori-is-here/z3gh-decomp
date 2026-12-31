#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Work {
    void *task;
    s32 slot;
    f32 time;
} Work;

typedef struct Task {
    u8 unknown_00[0x1C];
    void *callback;
} Task;

typedef struct Pad {
    u16 pressed;
    u8 unknown_02[0xB6];
} Pad;

extern Work *g_mode_reset_word_0042855C;
extern s8 D_0046A5D6[];
extern Pad D_0058664E[];
extern f32 func_002B7BA0(void);
extern void func_0012E450(f32);
extern void set_audio_route_state(s32, s32);
extern void request_audio_resource_on_route(s32, s32, s32);
extern void cleanup_audio_routes(s32);
extern void call_sif_rpc_operation_0x14(s32);
extern void retire_tcb_records_for_callback_slot(s32);
extern void begin_fade_decrement(s32, s32);
extern void begin_fade_increment_with_callbacks(s32, s32, s32);
extern void func_001F3620(s32, s32);
extern void func_001F3610(void);
extern void retire_tcb_record(void *);
extern void func_00311B30(void *);

static inline void update_time(Task *task)
{
    Work *work = g_mode_reset_word_0042855C;

    work->time += func_002B7BA0();
    if (work->time >= 90.0f) {
        func_0012E450(1.0f);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, 0x21058, 0);
        set_task_callback((void *)task, func_00311B30);
    }
}

/* Plays a sound after 90 frames and leaves the scene after 960 frames or on a button. */
void func_00311CA0(Task *task)
{
    Work *work;

    update_time(task);
    work = g_mode_reset_word_0042855C;
    if ((D_0058664E[D_0046A5D6[0]].pressed & 8) || work->time >= 960.0f) {
        cleanup_audio_routes(1);
        call_sif_rpc_operation_0x14(0);
        retire_tcb_records_for_callback_slot(work->slot);
        begin_fade_decrement(11, 0);
        begin_fade_increment_with_callbacks(10, 0, 0);
        func_001F3620(12, 0);
        func_001F3610();
        if (work->task != NULL) {
            retire_tcb_record(work->task);
            work->task = NULL;
        }
    }
}
