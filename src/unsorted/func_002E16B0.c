#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Speech {
    u8 unknown_00[8];
    void *track;
    u32 resource;
    void *task;
    f32 step;
    void (*finished)(void);
    s32 mouth;
    f32 time;
    s32 track_index;
    u8 unknown_28[8];
    f32 delay;
    f32 waited;
    s32 route;
    u8 unknown_3C[0x14];
    s32 state;
} Speech;
extern Speech *D_00428504;
extern u8 *g_mode_reset_word_00428500;
extern u16 D_0058664C[], D_00586704[];
extern void func_002E10E0(void);
extern void func_002DB7C0(s32);
extern void func_002DB530();
extern void func_002E1450();
static inline s32 speech_state(void)
{
    if ((s32)D_00428504 == 0)
        return 0;
    return D_00428504->state;
}
static inline void start_speech(u32 resource, s32 track, f32 delay)
{
    Speech *speech = D_00428504;

    set_task_callback(speech->task, func_002DB530);
    speech->waited = 0;
    D_00428504->time = 0;
    speech->resource = resource;
    speech->delay = delay;
    speech->track_index = track;
    speech->finished = 0;
    speech->state = 0;
}
void func_002E16B0(void)
{
    u8 *scene = g_mode_reset_word_00428500;

    func_002E10E0();
    func_002DB7C0(0);
    if (*D_0058664C | *D_00586704)
        *(void **)(scene + 0x398) = func_002E1450;
    if (speech_state() == 2) {
        start_speech(0x210FB, 2, 70.0f);
        func_002DB7C0(2);
        *(void **)(scene + 0x398) = func_002E1450;
    }
}
