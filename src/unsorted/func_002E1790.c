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
    s32 track_count;
    u8 unknown_2C[4];
    f32 delay;
    f32 waited;
    s32 route;
    u8 unknown_3C[0x14];
    s32 state;
} Speech;
extern Speech *D_00428504;
extern void func_002DB530();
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
typedef struct Scene { u8 unknown_000[0x370]; void (*update)(); u8 unknown_374[0x24]; void (*input)(); u8 unknown_39C[8]; u32 choice; u8 unknown_3A8[0xC]; f32 time; } Scene;
extern Scene *g_mode_reset_word_00428500;
extern f32 D_0042803C;
extern void func_002E1450();
extern void func_002DB7C0(s32);
extern void func_002E16B0(void);
static inline void say(s8 number)
{
    s32 lines[37] = {
        0x10F9, 0x10FA, 0x10FB, 0x10FC, 0x10FD, 0x10FE, 0x10FF, 0x1100,
        0x1101, 0x1102, 0x1103, 0x1104, 0x1105, 0x1106, 0x1107, 0x1108,
        0x1109, 0x110A, 0x110B, 0x110C, 0x110D, 0x110E, 0x110F, 0x1110,
        0x1111, 0x1112, 0x1113, 0x1114, 0x1115, 0x1116, 0x1117, 0x1118,
        0x1119, 0x111A, -1, -1, -1,
    };

    if (number != -1 && lines[number] != -1) {
        Speech *speech = D_00428504;

        s32 track = number;

        if (speech->track_count <= track || track < 0)
            track = 0;
        speech->track_index = track;
        speech->time = 0;
        start_speech(lines[number] | 0x20000, number, 30.0f);
    }
}
void func_002E1790(void)
{
    Scene *scene = g_mode_reset_word_00428500;

    func_002E1450();
    scene->time += D_0042803C;
    if (!(scene->time <= 30.0f)) {
        scene->time = 0;
        say(0);
        func_002DB7C0(0);
        scene->input = func_002E16B0;
    }
}
