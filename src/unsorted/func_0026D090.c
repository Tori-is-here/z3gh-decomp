#include "m2c_prelude.h"

typedef struct Work {
    u8 unknown_00[0x58];
    void *panel;
    u8 unknown_5C[0xB];
    s8 mode;
    u8 unknown_68[4];
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work *work;
} Task;

typedef struct Mode {
    u8 unknown_00[0x18];
    Task *task;
} Mode;

extern Mode *g_mode_reset_word_00428388;
extern f32 D_004960CC[];
extern void set_global_flag_001F35C0(void);
extern void func_002BD930(void);
extern void func_00294360(void);
extern void func_002943F0(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_state(s32, s32);
extern void func_00285860(void);
extern void func_00285780(s64, s32);
extern void func_0026CFA0(void);
extern Task *register_tcb(void *, void *, u32, u32, u32, const char *);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset(void *, s32, u32);
extern void *func_002C8670(s32, s16, s32);
extern void func_0026CDF0(void);

void func_0026D090(s16 kind, s8 option)
{
    Mode *mode = g_mode_reset_word_00428388;
    Task *task;
    Work *work;

    set_global_flag_001F35C0();
    func_002BD930();
    func_00294360();
    func_002943F0(6, 0, 0, 0, 0, 0, 0, 0, 31);
    if (kind == 1) {
        set_audio_route_gain(0, D_004960CC[0]);
        request_audio_resource_on_route(0, 0x210AD, 0);
        set_audio_route_state(0, 0);
        func_00285860();
        func_00285780(-1, -1);
        func_0026CFA0();
        return;
    }
    task = register_tcb(func_0026CDF0, 0, 0x1001, 8, 2, "# VS MODE #");
    mode->task = task;
    task->work = work = allocate_pool_block(sizeof(Work), 0, "mn_vsmode.c", 223);
    memset(work, 0, sizeof(Work));
    work->panel = func_002C8670(0x107C9, 0x2000, 0);
    work->mode = option;
}
