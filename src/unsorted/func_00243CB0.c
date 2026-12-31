#include "m2c_prelude.h"

typedef struct Node Node;

typedef struct World {
    u8 unknown_0000[0x8918];
    s32 fighter_count;
    u8 unknown_891C[0x10];
    s32 is_hidden;
} World;

typedef struct Panel {
    u8 unknown_00[0x14];
    s32 *sources;
} Panel;

typedef struct Globals {
    u8 unknown_0000[0x1110];
    u8 *textures;
    Panel *panel;
} Globals;

typedef struct State {
    s32 flags;
    u8 unknown_04[0x14];
    s32 target;
    s32 unknown_1C;
    s32 power;
    u8 unknown_24[0x10];
    f32 time;
    u8 unknown_38[0x16];
    s16 unknown_4E;
    u8 unknown_50[8];
    s16 unknown_58;
    s16 unknown_5A;
} State;

typedef struct Meter {
    u8 unknown_00[0x10];
    s32 power;
    u8 unknown_14[0x26];
    s16 unknown_3A;
    s16 unknown_3C;
    u8 unknown_3E[0xB6];
    f32 unknown_F4;
    u8 unknown_F8[8];
    f32 position[4];
} Meter;

typedef struct Status {
    u8 unknown_00[0x10];
    s32 power;
    s32 unknown_14;
    s32 target;
} Status;

typedef struct Side {
    u8 unknown_00[0x5C];
    Node *node;
    u8 unknown_60[4];
} Side;

typedef struct Board {
    u8 unknown_000[0x210];
    Side sides[4];
} Board;

extern World *g_render_data_base;
extern Globals *D_00427A04;
extern Board D_00541CE0;
extern f32 D_00428304;
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void apply_render_position_vector(f32 *);
extern Node *build_render_node_from_source(s32, f32);
extern void collect_render_node_graph(Node *, s32);
extern s32 func_0021E790(s32);
extern s32 func_0021EA20(s32);
extern Status *func_0021EA50(s32);
extern Status *func_0021EA70(s32);
extern State *func_0021EC40(s32);
extern Meter *func_0021EC70(s32);
extern void func_00241A30(s32);
extern void func_00241B00(s32);
extern void func_00242020(s32);
extern void func_00242310(s32);
extern void func_00242550(s32);
extern void func_00242710(s32);
extern void func_00242AC0(s32);
extern s32 func_002438B0(s32);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);
extern void set_render_record_value(Node *, s32, f32);
extern void set_resource_translation_context(u8 *, s32);
extern void update_render_animation_node(Node *);

static inline void use_textures(u8 *textures, s32 flags)
{
    s32 value = 0;
    s32 mode = value;

    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = mode;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = value;
}

static inline Node *get_node(s32 i)
{
    return D_00541CE0.sides[i].node;
}

/* Updates the power gauges at the top of the fight screen. */
void func_00243CB0(void)
{
    Globals *globals = D_00427A04;
    s32 i;

    if (g_render_data_base->is_hidden)
        return;
    else {
        for (i = 0; i < g_render_data_base->fighter_count; i++) {
            s32 player = func_0021EA20(i);
            Meter *meter = func_0021EC70(player);
            Status *shown = func_0021EA70(player);
            State *state = func_0021EC40(player);
            Status *status = func_0021EA50(player);
            u32 flags;

            if (state->flags & 0x20000) {
                use_textures(globals->textures, 0x4010000);
                if (D_00541CE0.sides[i].node != NULL) {
                    Node *node = get_node(i);

                    push_render_state_record(NULL);
                    apply_render_position_vector(meter->position);
                    node = get_node(i);
                    set_render_record_value(node, 1, meter->unknown_F4);
                    update_render_animation_node(D_00541CE0.sides[i].node);
                    pop_render_state_record();
                } else {
                    D_00541CE0.sides[i].node =
                        build_render_node_from_source(globals->panel->sources[0x18], 600.0f);
                }
            } else if (D_00541CE0.sides[i].node != NULL) {
                collect_render_node_graph(D_00541CE0.sides[i].node, 1);
                D_00541CE0.sides[i].node = NULL;
            }
            state->target = func_002438B0(i);
            if (state->target != status->target) {
                state->unknown_4E = -2;
                state->unknown_1C = 0;
            }
            if (state->flags & 0x100000) {
                state->time += D_00428304;
                if (state->power < meter->power)
                    state->power = meter->power;
                if (meter->power < 7000)
                    state->flags &= ~0x400;
            } else if (state->flags & 0x200) {
                state->time += D_00428304;
                if (meter->power / 1000 < shown->power / 1000 || !(state->time <= 10.0f))
                    state->flags ^= 0x200;
                if (meter->power / 1000 > shown->power / 1000)
                    state->time = 0.0f;
            } else if (state->flags & 0x400) {
                state->time += D_00428304;
                if (meter->power < 7000)
                    state->flags ^= 0x400;
            } else if (meter->power == 7000) {
                state->flags &= ~0x200;
                state->flags |= 0x400;
                state->time = 0.0f;
            } else if (meter->power / 1000 > shown->power / 1000) {
                state->flags |= 0x200;
                state->time = 0.0f;
            }
            state->unknown_58 = meter->unknown_3A;
            state->unknown_5A = meter->unknown_3C;
            use_textures(globals->textures, 0x4010000);
            func_00242AC0(i);
            func_00242710(i);
            func_00242550(i);
            func_00242310(i);
            func_00242020(i);
            if (func_0021E790(0x200000))
                func_00241B00(i);
            if (func_0021E790(0x100000))
                func_00241A30(i);
            flags = state->flags;
            if (flags & 2)
                state->flags = flags ^ 2;
        }
    }
}
