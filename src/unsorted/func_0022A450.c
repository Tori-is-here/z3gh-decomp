#include "m2c_prelude.h"

typedef struct Message {
    s32 actor;
    s32 kind;
} Message;

typedef struct State {
    u32 flags;
} State;

typedef struct Render {
    u8 unknown_0000[0x8918];
    s32 count;
} Render;

typedef struct Work {
    u8 unknown_0000[0x1070];
    s16 mode;
    u8 unknown_1072[0x3E];
    u32 flags;
    s32 first;
    s32 second;
} Work;

extern Work *D_00427A04;
extern Render *g_render_data_base;
extern State *func_0021EC40(s32);
extern void func_00243A40(s32);
extern s32 find_character_animation_scale_key_index(s32);
extern void func_0021E7F0(s32, s32);

static inline s32 get_kind(Message *message, Work *work)
{
    if (work->mode == 2 && message->kind == 3)
        return 2;
    return message->kind;
}

void func_0022A450(Message *message)
{
    Work *work = D_00427A04;
    State *state = func_0021EC40(message->actor);
    s32 restore = 0;
    s32 i;

    for (i = 0; i < g_render_data_base->count; i++) {
        State *other = func_0021EC40(i);

        if ((work->flags & 8) && (other->flags & 0x80))
            restore = 1;
        other->flags &= 0x31C900;
        other->flags |= 0xA;
    }
    if (restore) {
        func_0021E7F0(find_character_animation_scale_key_index(work->first),
                      find_character_animation_scale_key_index(work->second));
        work->flags ^= 8;
    }
    switch (get_kind(message, work)) {
    case 0:
        state->flags |= 0x4000;
        break;
    case 2:
        state->flags |= 0x8000;
        break;
    case 3:
        state->flags |= 0x10000;
        break;
    default:
        state->flags |= 0x4000;
        return;
    }
    func_00243A40(message->actor);
}
