#include "m2c_prelude.h"

typedef struct Motion {
    u8 unknown_00[0x1A];
    s16 duration;
} Motion;
typedef struct Actor {
    u8 unknown_0000[0x13A4];
    s16 duration;
    u8 unknown_13A6[0x94E];
    Motion *motion;
} Actor;
typedef struct Lesson {
    Actor *actor;
    s32 unknown_04;
    s32 unknown_08;
    s32 step;
    s32 first_step;
} Lesson;
extern u8 *g_render_data_base;
extern Lesson *D_004284E8;
extern void func_001E1E60(Actor *, s32);
extern void func_002F5870(s32, s32);
extern void func_0022AA80(s32, s32 *);
extern void func_002F3ED0(s32);

void func_002D4240(void)
{
    s32 arguments[4];
    Lesson *lesson = D_004284E8;

    g_render_data_base[0x8AED] = 1;
    switch (lesson->step) {
    case 30:
        func_001E1E60(lesson->actor, 1);
        break;
    }
    lesson->actor->duration = lesson->actor->motion->duration;
    func_002F5870(lesson->unknown_04, lesson->step - lesson->first_step);
    arguments[0] = 0;
    func_0022AA80(39, arguments);
    func_002F3ED0(0);
}
