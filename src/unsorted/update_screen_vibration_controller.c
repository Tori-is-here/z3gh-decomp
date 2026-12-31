#include "m2c_prelude.h"

typedef struct Vibration {
    s32 controller;
    s32 slot;
    u8 start;
    u8 target;
    u8 flags;
    u8 random;
    f32 elapsed;
    f32 duration;
} Vibration;
typedef struct Task {
    u8 unknown_00[0x30];
    Vibration vibration;
} Task;
typedef struct Command {
    u16 type;
    u8 level;
    u8 secondary;
} Command;
typedef struct Render {
    u8 unknown_0000[0x892C];
    s32 is_paused;
    f32 frame_time;
    u8 unknown_8934[0x50];
    s16 unknown_8984;
} Render;
extern Render *g_render_data_base;
extern void retire_tcb_record(Task *);
extern void func_00320990(s32);
extern u32 advance_pseudorandom_state(s32);
extern void *memset(void *, s32, u32);
extern void allocate_animation_event_subscription(Command *, s32, s32, s32);

static inline s32 is_paused(Render *render)
{
    return (render != 0) ? render->is_paused : 0;
}

static inline s32 get_random(u32 count)
{
    return advance_pseudorandom_state(0x20) % count;
}

static inline void fade_out(Vibration *vibration, u8 level)
{
    vibration->start = level;
    vibration->target = 0;
    vibration->duration = 100.0f;
    vibration->elapsed = 0.0f;
    vibration->flags &= ~2;
    vibration->flags |= 1;
}

void update_screen_vibration_controller(Task *task)
{
    Render *render = g_render_data_base;
    Vibration *vibration = &task->vibration;
    s32 level;
    f32 rate;
    u8 levels[8];
    Command command;

    if (render == 0 || !(vibration->elapsed <= vibration->duration)) {
        retire_tcb_record(task);
        return;
    }
    if (is_paused(render)) {
        func_00320990(vibration->slot);
        return;
    }
    rate = vibration->elapsed / vibration->duration;
    level = vibration->start * (1.0f - rate) + vibration->target * rate;
    if (vibration->flags & 4)
        level += vibration->random * (get_random(200) - 100) / 100;
    if (level > 255)
        level = 255;
    if (level < 0)
        level = 0;
    level = (u8)level;
    memset(levels, 0, 8);
    if (((vibration->flags & 2) || (level & 0xFF) >= 128) && !(vibration->flags & 1))
        levels[1] = ((level & 0xFF) - 128) | 1;
    levels[0] = level;
    command.type = 0x1000;
    command.level = levels[0];
    command.secondary = levels[1];
    allocate_animation_event_subscription(&command, vibration->slot, 0x20, 0x40000000);
    vibration->elapsed += g_render_data_base->frame_time;
    if (g_render_data_base->unknown_8984 == 0 && !(vibration->duration - vibration->elapsed < 100.0f))
        fade_out(vibration, level);
    if (!(vibration->elapsed < 500.0f) && !(vibration->duration < 600.0f))
        fade_out(vibration, level);
}
