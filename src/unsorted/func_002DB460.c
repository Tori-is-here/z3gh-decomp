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
extern s32 sample_short_time_track_value(void *, f32, s32);
extern void func_002DB3A0(void);
extern void func_002DB600();
extern s32 audio_routes_all_report_state_0_or_5(s32);
void func_002DB460(void *task)
{
    Speech *speech = D_00428504;

    if (speech->track == 0) {
        speech->mouth = 0;
    } else {
        speech->mouth = sample_short_time_track_value(speech->track, speech->time, speech->track_index);
        if (speech->mouth < 0 || speech->mouth >= 6)
            speech->mouth = 5;
    }
    func_002DB3A0();
    D_00428504->time += D_00428504->step;
    if (audio_routes_all_report_state_0_or_5(speech->route)) {
        set_task_callback(task, func_002DB600);
        speech->state = 2;
    }
}
