#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0x13A4];
    s16 animation;
} Actor;
typedef struct Scene {
    u8 unknown_0000[0x8974];
    Actor *actors[2];
} Scene;
typedef struct Script {
    u8 unknown_00[0x14];
    s32 priority;
    s32 group;
} Script;
typedef struct Command {
    u8 unknown_00[0x2C];
    s32 *arguments;
} Command;
typedef struct Vibration {
    s32 player;
    s32 animation;
    s8 repeat;
    s8 strength;
    s8 length;
    s8 kind;
    f32 time;
    f32 delay;
} Vibration;
typedef struct Task {
    u8 unknown_00[0x30];
    Vibration vibration;
} Task;
extern Scene *g_render_data_base;
extern Task *D_00428170[2];
extern u8 D_004208D0[];
extern void *memset(void *, s32, u32);
extern void clear_screen_vibration_controller(void);
extern void update_screen_vibration_controller(void);
extern Task *register_tcb(void (*)(void), void (*)(void), s32, s32, s32, void *);
s32 func_001CCBF0(Script **script, Command *command)
{
    s32 *arguments = command->arguments;
    s32 kind = arguments[0];
    s32 length = arguments[1];
    s32 delay = arguments[2];
    s32 strength = arguments[3];
    s32 repeat = arguments[4];
    s32 player = arguments[5];
    Actor *actor = g_render_data_base->actors[player];
    s32 animation = actor->animation;
    Task *task;
    Vibration *vibration;

    if ((s16)animation <= -1)
        return 1;
    task = D_00428170[player];
    if (task == 0) {
        task = register_tcb(update_screen_vibration_controller, clear_screen_vibration_controller, 0x5380,
                             (*script)->priority, (*script)->group, D_004208D0);
        D_00428170[player] = task;
    }
    vibration = &task->vibration;
    memset(vibration, 0, sizeof(Vibration));
    vibration->player = player;
    vibration->animation = actor->animation;
    vibration->time = 0.0f;
    vibration->delay = delay;
    vibration->repeat = repeat;
    vibration->strength = strength;
    vibration->length = length;
    vibration->kind = kind;
    return 1;
}
