#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Config { s32 file; s32 unknown_04; s32 unknown_08; s32 unknown_0C; s32 width; s32 height; s32 unknown_18; s32 unknown_1C; void *buffer; s16 unknown_24; } Config;
typedef struct State { s32 unknown_00; s32 unknown_04; s32 unknown_08; } State;
extern void *D_0042795C;
extern s32 D_0042857C;
extern f32 D_004960CC[];
extern s32 create_sofdec_playback_slot(Config *);
extern void func_00143D30(s32, f32);
extern void func_0031A080();
void func_0031A100(u8 *task)
{
    State *state = (State *)(task + 0x30);
    Config config;
    config.file = 0x11;
    config.unknown_04 = -1;
    config.unknown_08 = 1;
    config.unknown_0C = 0x300000;
    config.width = 0xE0;
    config.unknown_18 = 3;
    config.unknown_1C = -1;
    config.height = 0xE0;
    config.unknown_24 = 0;
    config.buffer = D_0042795C;
    D_0042857C = create_sofdec_playback_slot(&config);
    func_00143D30(D_0042857C, D_004960CC[0]);
    state->unknown_04 = 0;
    state->unknown_08 = 0;
    set_task_callback(task, func_0031A080);
}
