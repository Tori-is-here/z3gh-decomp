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
extern f32 D_004960D4[];
extern void func_002DB3A0(void);
extern void func_002DB460();
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
void func_002DB530(void *task)
{
    Speech *speech = D_00428504;

    speech->mouth = 5;
    func_002DB3A0();
    if (speech->waited >= speech->delay) {
        set_task_callback(task, func_002DB460);
        D_00428504->time = 0;
        if (speech->finished)
            speech->finished();
        speech->finished = 0;
        set_audio_route_gain(speech->route, *D_004960D4);
        set_audio_route_state(speech->route, 0);
        request_audio_resource_on_route(speech->route, speech->resource, 0);
        speech->state = 1;
    }
    speech->waited += speech->step;
}
