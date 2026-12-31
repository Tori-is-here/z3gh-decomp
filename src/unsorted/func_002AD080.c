#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Sounds {
    u8 unknown_000[0xE10];
    s32 values[8];
} Sounds;

typedef struct Script {
    u8 unknown_000[0xC];
    s32 flags;
    u8 unknown_010[0x30];
    void *picture_task;
    u8 unknown_044[0x24];
    s32 picture_state;
    u8 unknown_06C[0x74];
    f32 view[4];
    s32 view_time;
    u8 unknown_0F4[0x3C];
    s32 effect;
    s32 unknown_134;
    s32 unknown_138;
    s32 unknown_13C;
    s32 unknown_140;
} Script;

extern Script *D_00428480;
extern s32 D_00427CB0;
extern s8 D_004284A0;
extern s8 D_00560130[];
extern char D_0055FFA0[][16];
extern Sounds D_0055EC10;
extern s32 call_sif_rpc_operation_0x21(s32);
extern void cleanup_audio_routes(s32);
extern void func_0012E450(f32);
extern s32 func_00145650(s32, s32, s32, s32);
extern s32 func_002896B0(void);
extern void func_0029EC80(char *, s32);
extern void func_0029ECD0(s32);
extern void func_0029ED50(s32, s32, s32);
extern void func_0029F180(s32);
extern void func_0029F1A0(f32 *, s32);
extern void func_002AD000(void *);

static inline void start_effect(Script *script)
{
    s32 kind = script->unknown_134;
    s32 level = script->unknown_138;

    if (level > 3)
        level = 3;
    func_0029ED50(kind, level, script->unknown_13C);
}

/* Ends the scene of a story script once its pictures are gone, and resets the sound. */
void func_002AD080(void *task)
{
    Script *script = D_00428480;
    s32 i;
    s32 j;

    if (!(script->flags & 1) || !(script->flags & 2))
        return;
    if (script->picture_task != 0) {
        if (script->picture_state <= 1)
            return;
        if (func_002896B0() <= 0)
            return;
    }
    if (script->effect != -1) {
        func_0029ECD0(script->effect);
        func_0029F180(D_00427CB0);
        D_00427CB0 = -1;
    }
    start_effect(script);
    if (script->unknown_140 != -1) {
        func_0029F1A0(script->view, script->view_time);
        script->unknown_140 = -1;
    }
    for (i = 0; i < D_004284A0; i++)
        func_0029EC80(D_0055FFA0[i], D_00560130[i]);
    D_004284A0 = 0;
    for (j = 0; j < 8; j++)
        func_00145650(1, j + 0x11122233, 0, D_0055EC10.values[j]);
    call_sif_rpc_operation_0x21(-1);
    cleanup_audio_routes(-1);
    func_0012E450(0.0f);
    set_task_callback(task, func_002AD000);
    script->flags = 0;
}
