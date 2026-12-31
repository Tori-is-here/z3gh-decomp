#include "m2c_prelude.h"
#include "task_callback.h"
#include "vu_inline.h"

typedef struct Speech {
    u8 unknown_00[0x10];
    void *task;
    u8 unknown_14[0x24];
    s32 route;
    u8 unknown_3C[0x14];
    s32 state;
} Speech;

typedef struct SceneState {
    u8 unknown_000[0x370];
    void (*update)(void);
    u8 unknown_374[0xC];
    s32 unknown_380;
    u8 unknown_384[0x30];
    f32 delay;
    f32 time;
} SceneState;

extern SceneState *g_mode_reset_word_00428500;
extern Speech *D_00428504;
extern f32 D_0042803C;
extern void func_002E20C0(f32, f32 *);
extern void cleanup_audio_routes(s32);
extern void func_002DB600(void);
extern void func_002E5830(void);

static inline void stop_speech(void)
{
    Speech *speech = D_00428504;

    if (speech != 0 && speech->task != 0) {
        set_task_callback(speech->task, func_002DB600);
        cleanup_audio_routes(speech->route);
        speech->state = 2;
    }
}

void func_002E5D10(void)
{
    SceneState *scene = g_mode_reset_word_00428500;
    f32 position[4];
    f32 alpha;

    vu_clear(position);
    if (scene->time >= 7.0f)
        position[0] = -380.0f * (scene->time - 7.0f) / 23.0f;
    if (scene->time < 18.0f)
        alpha = 1.0f - scene->time / 18.0f;
    else
        alpha = 0.0f;
    func_002E20C0(alpha, position);
    scene->time += D_0042803C;
    if (scene->time >= 30.0f)
        scene->unknown_380 = 0;
    if (scene->delay > 95.0f) {
        stop_speech();
        scene->update = func_002E5830;
    }
}
