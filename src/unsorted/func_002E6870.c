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
typedef struct Scene { u8 unknown_000[0xA0]; void *unknown_0A0; u8 unknown_0A4[0x2CC]; void (*update)(); u8 unknown_374[0x18]; void (*leave)(); u8 unknown_390[4]; void (*draw)(); u8 unknown_398[12]; u32 choice; f32 unknown_3A8; u8 unknown_3AC[8]; s32 unknown_3B4; } Scene;
extern Scene *g_mode_reset_word_00428500;
extern u16 D_0058664E[], D_005866AE[], D_00586706[], D_00586766[];
extern void func_002E1450();
extern void func_002E4570();
static inline void say(s32 number)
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

        if (track < 0 || track >= speech->track_count)
            track = 0;
        speech->track_index = track;
        speech->time = 0;
        start_speech(lines[number] | 0x20000, number, 30.0f);
    }
}
extern void func_002E61D0(), func_002E0B00(), func_002E0CC0(), func_002E5E70(), func_002E0780(), func_002DFE20(), func_002E4130(), func_002DD640(), func_002E2DA0(), func_002DCA80(), func_002DCB90(), func_002DC620(), func_002DC0D0();
extern void set_render_record_value(void *, s32, f32);
extern s8 D_004960D9[];
static inline void set_mode(void (*update)(), void (*draw)(), void (*leave)())
{
    Scene *scene = g_mode_reset_word_00428500;
    scene->update = update;
    scene->draw = draw;
    scene->leave = leave;
}
static inline void open_first(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    scene->update = func_002E61D0;
    scene->draw = func_002E0B00;
    scene->leave = func_002E0CC0;
    set_render_record_value(scene->unknown_0A0, 1, 0.0f);
}
static inline void open_last(void)
{
    s32 numbers[2] = {0x24, 0x23};
    set_mode(func_002DC620, func_002DC0D0, 0);
    say(numbers[*D_004960D9]);
}
void func_002E6870(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    u32 choice;
    choice = scene->choice;
    scene->unknown_3B4 = 0;
    scene->unknown_3A8 = 0;
    switch (choice) {
    case 0:
        open_first();
        break;
    case 1:
        set_mode(func_002E5E70, 0, func_002E0780);
        break;
    case 2:
        func_002DFE20();
        break;
    case 3:
        set_mode(func_002E4130, 0, func_002DD640);
        break;
    case 4:
        set_mode(func_002E2DA0, func_002DCA80, func_002DCB90);
        break;
    case 5:
        {
            s32 numbers[2] = {0x24, 0x23};
            set_mode(func_002DC620, func_002DC0D0, 0);
            say(numbers[*D_004960D9]);
        }
        break;
    default:
        open_first();
        break;
    }
}
