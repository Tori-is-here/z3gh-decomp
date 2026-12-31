#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Actor {
    u8 unknown_0000[0x40];
    f32 position[4];
    u8 unknown_0050[0xB0];
    f32 previous_position[4];
    u8 unknown_0110[0xBA4];
    s16 is_first_action;
} Actor;
typedef struct Event { Actor *actor; s32 kind; } Event;
typedef struct Effect { s32 unknown_00[8]; } Effect;
typedef struct Mode { s32 selector; s32 enabled; s32 unknown_08[2]; } Mode;
typedef struct Render {
    u8 unknown_0000[0x895C];
    f32 unknown_895C;
    u8 unknown_8960[0x14];
    Actor *actors[2];
    u8 unknown_897C[0x171];
    s8 control_active;
    u8 unknown_8AEE[4];
    s8 meta_active;
    s8 meta_side;
    u8 unknown_8AF4[5];
    s8 unknown_8AF9;
} Render;
extern Render *g_render_data_base;
extern void func_001B25E0(s32, f32, f32);
extern void func_0024B710(s32, Event);
extern void *memset(void *, s32, u32);
extern void func_0021D270(s32, Effect *);
extern void func_001AA3A0(s32, s32);
extern void func_001EA470(s32, s32, s32, s32, f32, f32);
extern void func_0022AA80(s32, void *);
extern void dispatch_character_state_action(Actor *, s32);
extern void reset_character_meta_control_state(void *);
void func_0023A8D0(Actor **pair)
{
    Render *render = g_render_data_base;
    Actor *first = pair[0];
    Actor *second;
    Event event;
    Effect effect;
    Mode mode;

    render->actors[0] = first;
    second = pair[1];
    render->actors[1] = second;
    reset_character_meta_control_state(0);
    render->meta_active = 1;
    render->meta_side = -1;
    render->unknown_895C = 0.0f;
    func_001B25E0(1, 0.5f, 0.0f);
    render->control_active = 1;
    vu_copy(first->previous_position, first->position);
    vu_copy(second->previous_position, second->position);
    first->is_first_action = 1;
    dispatch_character_state_action(first, 0x1D);
    second->is_first_action = 0;
    dispatch_character_state_action(second, 0x1D);
    event.actor = first;
    event.kind = 2;
    func_0024B710(-1, event);
    event.actor = second;
    func_0024B710(-1, event);
    memset(&effect, 0, sizeof(effect));
    func_0021D270(10, &effect);
    func_001AA3A0(2, 0);
    func_001EA470(1, 0x1F, 0, 0, 0.0f, 1.0f);
    mode.selector = -1;
    mode.enabled = 1;
    func_0022AA80(0x2E, &mode);
    func_0022AA80(0x34, 0);
    render->unknown_8AF9 = 1;
}
