#include "m2c_prelude.h"

typedef struct Node Node;

typedef struct Panel {
    u8 unknown_00[0x1C];
    void **timelines;
} Panel;

typedef struct Globals {
    u8 unknown_0000[0x1110];
    u8 *textures;
    Panel *panel;
} Globals;

typedef struct State {
    s32 flags;
    u8 unknown_04[0x20];
    f32 time;
} State;

typedef struct Record {
    u8 unknown_00[0x38];
    s32 count;
} Record;

typedef struct Side {
    void *lines[3];
    u8 unknown_0C[0x48];
    Record *records[2];
    s32 unknown_5C;
    Node *node;
} Side;

typedef struct Board {
    u8 unknown_000[0x210];
    Side sides[4];
} Board;

extern Globals *D_00427A04;
extern Board D_00541CE0;
extern f32 D_00428304;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void advance_render_animation_node(Node *, f32);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void func_0020B650(Record *);
extern s32 func_0021E7B0(s32);
extern s32 func_0021EA20(s32);
extern State *func_0021EC40(s32);
extern void func_00242550(s32);
extern void set_record_word_0x38_to_minus_one(Record *);
extern void set_resource_translation_context(u8 *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

/* Draws the flash of one power gauge while its power changes. */
void func_00241850(s32 index)
{
    s32 player = func_0021EA20(index);
    Globals *globals = D_00427A04;
    Side *side = &D_00541CE0.sides[index];
    State *state = func_0021EC40(player);

    if (!func_0021E7B0(1))
        return;
    func_00242550(index);
    use_textures(globals->textures, 0x4010000);
    switch (state->flags & 0x1C000) {
    case 0x4000:
        break;
    case 0x8000:
        build_render_record_from_timeline(globals->panel->timelines[index + 0x9A], side->lines[1],
                                          state->time);
        break;
    case 0x10000:
        if (!func_0021E7B0(1))
            return;
        build_render_record_from_timeline(globals->panel->timelines[index + 0xA4], side->lines[2],
                                          *(volatile f32 *)&state->time);
        build_render_record_from_timeline(globals->panel->timelines[index + 0xC0], side->lines[0],
                                          state->time);
        advance_render_animation_node(side->node, 1.0f);
        if (side->records[0] != 0) {
            func_0020B650(side->records[0]);
            if (side->records[0]->count < 0) {
                set_record_word_0x38_to_minus_one(side->records[0]);
                side->records[0] = 0;
            }
        }
        if (side->records[1] != 0) {
            func_0020B650(side->records[1]);
            if (side->records[1]->count < 0) {
                set_record_word_0x38_to_minus_one(side->records[1]);
                side->records[1] = 0;
            }
        }
        break;
    }
    state->time += D_00428304;
}
