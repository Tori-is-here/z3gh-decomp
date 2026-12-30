#include "m2c_prelude.h"
#include <stdint.h>

typedef void (*PhaseHook)(void);
typedef struct SceneTask SceneTask;
struct SceneTask { u8 prefix[0x30]; s32 phase; };
typedef struct {
    u8 prefix[0x8918];
    s32 actor_count;
    u8 gap[0x1C];
    s32 mode;
    u8 gap2[0x74];
    u32 clock_word;
    u8 gap3[0x138];
    u8 ready;
} SceneState;

extern SceneState *D_00428160;
extern PhaseHook D_0041F8E0[], D_0041F920[], D_0041F950[];
extern const char D_0041FA18[], D_0041FA28[], D_0041FA40[];
extern const char D_0041FA50[], D_0041FA60[], D_0041FA70[];
extern void begin_fade_decrement_with_callbacks(s32, PhaseHook, void (*)(f32));
extern SceneTask *register_tcb(u32, u32, u32, u32, u32, const char *);
extern void retire_tcb_record(SceneTask *);
extern void set_gs_display_output_option(s32);
extern void func_001B1F20(void);
extern void func_001B1D70(void);
extern void func_001B1C90(void);
extern void func_001B1B40(void);
extern void func_001B1880(void);
extern void func_001B1860(void);

#define CALLBACK_ADDRESS(fn) ((u32)(uintptr_t)(fn))

void func_001B20F0(SceneTask *task)
{
    SceneState *scene;
    s32 *phase_index;
    PhaseHook phase;
    PhaseHook *init;
    phase_index = &task->phase;
    phase = D_0041F8E0[*phase_index];
    scene = D_00428160;
    if (phase) {
        phase();
        ++(*phase_index);
        return;
    }
    *phase_index = 0;
    scene->clock_word = 0;
    scene->ready = 1;
    {
        PhaseHook callback;
        init = D_0041F920;
        while ((callback = *init) != 0) {
            callback();
            ++init;
        }
    }
    begin_fade_decrement_with_callbacks(10, 0, 0);
    register_tcb(CALLBACK_ADDRESS(func_001B1F20), 0, 0x4100, 0x20, 0x80000002, D_0041FA18);
    register_tcb(CALLBACK_ADDRESS(func_001B1D70), 0, 0x3000, 0x20, 0x80000004, D_0041FA28);
    register_tcb(CALLBACK_ADDRESS(func_001B1C90), 0, 0x3F00, 0x20, 0x80000004, D_0041FA40);
    register_tcb(CALLBACK_ADDRESS(func_001B1B40), 0, 0x3900, 0x20, 0x80000004, D_0041FA50);
    register_tcb(CALLBACK_ADDRESS(func_001B1880), 0, 0x9F10, 0x20, 0x80000002, D_0041FA60);
    if (D_00428160->actor_count > 2)
        register_tcb(CALLBACK_ADDRESS(func_001B1860), 0, 0x9FF0, 0x20, 0x80000004, D_0041FA70);
    D_0041F950[D_00428160->mode]();
    set_gs_display_output_option(0);
    retire_tcb_record(task);
}
