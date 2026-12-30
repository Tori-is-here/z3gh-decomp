#include "m2c_prelude.h"
typedef struct Line { s8 flags, player, kind, action; void (*callback)(void); } Line;
typedef struct Script { s32 count; Line *lines; } Script;
typedef struct State { s32 unknown_00, unknown_04, unknown_08, mode, unknown_10; Script *script; Line *previous, *current; s32 number; s32 unknown_24; u8 unknown_28[0x20]; s32 text_number; u8 *text; u8 unknown_50[8]; u8 *texts; } State;
extern State *D_00428538;
extern void (*D_00410640[])(void);
extern u8 *g_render_data_base;
extern void dispatch_character_state_action(void *, s32);
static inline void set_text(State *state)
{
    u8 *texts = state->texts;
    s32 number = state->text_number;
    state->text = texts + ((s32 *)(*(s32 *)(texts + 0x14) + (s32)texts))[number - *(s32 *)(texts + 0x18)];
}
static inline void set_line(State *state, Line *line)
{
    state->previous = line;
    state->current = 0;
}
static inline void play_action(s32 player, s32 action, s32 smooth)
{
    u8 *character = g_render_data_base + player * 0x2030 + 0x830;
    if (*(s32 *)(character + 0xB70) != action) {
        *(s16 *)(character + 0xCB4) = 1;
        *(s32 *)(character + 0xB70) = action;
        *(s16 *)(character + 0xCB6) = 1;
        dispatch_character_state_action(character, 15);
        if (smooth) {
            *(f32 *)(character + 0xCA4) = 0.1f;
            *(f32 *)(character + 0xCA8) = 0.05f;
        } else {
            *(f32 *)(character + 0xCA4) = 1.0f;
            *(f32 *)(character + 0xCA8) = 0.0f;
        }
    }
}
void func_002F4FE0(void)
{
    State *state = D_00428538;
    Line *previous;
    Line *line;
    state->current = &state->script->lines[state->number];
    previous = state->previous;
    line = state->current;
    state->unknown_24 = 0;
    if (line->callback)
        line->callback();
    if (line->flags & 4) {
        if (state->mode == 1)
            D_00410640[2]();
        else
            state->mode = -1;
        set_line(state, line);
        return;
    }
    if (line->flags & 1) {
        if (previous) {
            if (previous->player != line->player && (previous->kind == 0 || previous->kind == 2)) {
                D_00410640[2]();
                set_line(state, line);
            } else {
                set_line(state, line);
                set_text(state);
                D_00410640[1]();
            }
        } else {
            set_line(state, line);
            set_text(state);
            D_00410640[0]();
        }
    } else {
        if (state->mode == 1)
            D_00410640[2]();
        set_line(state, line);
    }
    if (line->flags & 2) {
        s32 smooth = state->number != 0;
        s32 action = line->action;
        action = action < 0 ? -action : action;
        play_action(line->player, action + 0x2D8, smooth);
    }
}
