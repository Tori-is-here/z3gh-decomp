#include "m2c_prelude.h"
#include "vu_inline.h"
#include "vector4.h"

typedef struct Node Node;

typedef struct Record {
    s32 unknown_00;
    s32 flags;
    u8 unknown_08[0x58];
} __attribute__((aligned(16))) Record;

typedef struct Timelines {
    u8 unknown_00[0x1C];
    void **items;
} Timelines;

typedef struct Globals {
    u8 unknown_0000[0x1104];
    u8 *effect_textures;
    s32 unknown_1108;
    void *descriptors;
    u8 *textures;
    Timelines *timelines;
} Globals;

typedef struct State {
    s32 flags, unknown_04, unknown_08;
    u8 unknown_0C[0x18];
    f32 time;
} State;

typedef struct Meter {
    s32 unknown_00, unknown_04;
    u8 unknown_08[8];
    s32 unknown_10, unknown_14;
} Meter;

typedef struct Side {
    s32 unknown_00;
    void *unknown_04, *unknown_08;
    Node *number;
    u8 unknown_10[0x3C];
    void *unknown_4C;
    s32 unknown_50;
    u8 *effects[2];
    s32 unknown_5C;
    Node *unknown_60;
} Side;

typedef struct Board {
    u8 unknown_000[0x210];
    Side sides[4];
} Board;

extern u8 *g_render_data_base;
extern Globals *D_00427A04;
extern f32 D_00427A4C, D_00427A50;
extern f32 D_00428280, D_00428284;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern Board D_00541CE0;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void build_render_record_from_timeline(void *, Record *, f32);
extern void collect_and_render_records_for_node(Node *);
extern void configure_view_projection_state(f32 *, f32, f32);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern void fill_default_view_projection_parameters(f32 *);
extern void func_0020C300(void);
extern void func_0020C3C0(s32);
extern void func_0021E130(Node *, u32);
extern s32 func_0021E790(s32);
extern s32 func_0021E7B0(s32);
extern s32 func_0021EA20(s32);
extern State *func_0021EC40(s32);
extern Meter *func_0021EC70(s32);
extern void func_0023F6C0(s32);
extern void func_002404C0(s32, s32, s32);
extern void func_002411A0(s32, s32, s32, s32);
extern void initialize_identity_matrix(f32 *);
extern void pop_render_state_record(void);
extern void pop_vu_register_states(s32);
extern void push_render_state_record(void *);
extern void push_vu_register_state(void *);
extern void render_record_if_active(void *);
extern void set_descriptor_context_pointer(void *);
extern void set_resource_translation_context(u8 *, s32);
extern void transform_four_vectors_with_two_global_matrices(void *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_frame(Globals *globals, Record *record, s32 side)
{
    use_textures(globals->textures, 0x4010000);
    push_render_state_record(NULL);
    build_render_record_from_timeline(globals->timelines->items[side + 2], record, 0.0f);
    pop_render_state_record();
    record->flags |= 0x18;
    render_record_if_active(record);
}

static inline void draw_number(Side *panel)
{
    if (func_0021E790(0x100000) && func_0021E7B0(0x80000000) && panel->number != NULL) {
        func_0021E130(panel->number, 0x1A);
        collect_and_render_records_for_node(panel->number);
    }
}

static inline void get(f32 *x, f32 *y)
{
    if (x)
        *x = D_00428280;
    if (y)
        *y = D_00428284;
}

void func_0023E9D0(s32 side)
{
    s32 player;
    Globals *globals;
    Side *panel;
    State *state;
    Meter *meter;
    f32 x, y;
    Record record;
    f32 view[24] __attribute__((aligned(16)));
    Vector4 position;

    player = func_0021EA20(side);
    globals = D_00427A04;
    panel = &D_00541CE0.sides[side];
    state = func_0021EC40(player);
    meter = func_0021EC70(player);

    switch (state->flags & 0x1C000) {
    case 0x4000:
    case 0x8000:
        func_0023F6C0(side);
        draw_frame(globals, &record, side);
        func_002411A0(side, state->unknown_04, state->unknown_08, meter->unknown_04);
        func_002404C0(side, meter->unknown_10, meter->unknown_14);
        render_record_if_active(panel->unknown_4C);
        if (panel->unknown_04 != NULL && (state->flags & 0x8000))
            render_record_if_active(panel->unknown_04);
        render_record_if_active(panel->unknown_08);
        draw_number(panel);
        break;
    case 0x10000:
        if (state->time < 40.0f) {
            func_0023F6C0(side);
            draw_frame(globals, &record, side);
            func_002411A0(side, state->unknown_04, state->unknown_08, meter->unknown_04);
            func_002404C0(side, meter->unknown_10, meter->unknown_14);
            render_record_if_active(panel->unknown_4C);
        }
        render_record_if_active(panel->unknown_08);
        func_0021E130(panel->unknown_60, 0x18);
        collect_and_render_records_for_node(panel->unknown_60);
        draw_number(panel);
        push_vu_register_state(NULL);
        initialize_identity_matrix(NULL);
        fill_default_view_projection_parameters(view);
        configure_view_projection_state(view, 0.0f, 0.0f);
        transform_four_vectors_with_two_global_matrices(NULL);
        if (globals->descriptors != NULL)
            set_descriptor_context_pointer(globals->descriptors);
        if (globals->effect_textures != NULL)
            set_resource_translation_context(globals->effect_textures, 0x4002000);
        func_0020C3C0(0);
        if (panel->effects[0] != NULL) {
            get(&x, &y);
            y = 165.0f - y;
            if (side & 1)
                x += 280.0f;
            else
                x -= 280.0f;
            push_vu_register_state(NULL);
            position.position.x = D_00427A4C * x;
            position.position.y = D_00427A4C * y;
            position.position.z = -15.0f;
            position.position.w = 1.0f;
            vu_translate(position.v);
            dispatch_descriptor_record_phase_callbacks(panel->effects[0]);
            pop_vu_register_states(1);
        }
        if (panel->effects[1] != NULL) {
            get(&x, &y);
            y = 160.0f - y;
            if (side & 1)
                x += 160.0f;
            else
                x -= 160.0f;
            push_vu_register_state(NULL);
            position.position.x = D_00427A50 * x;
            position.position.y = D_00427A50 * y;
            position.position.z = -20.0f;
            position.position.w = 1.0f;
            vu_translate(position.v);
            dispatch_descriptor_record_phase_callbacks(panel->effects[1]);
            pop_vu_register_states(1);
        }
        transform_four_vectors_with_two_global_matrices(g_render_data_base ? g_render_data_base + 0x60
                                                                           : NULL);
        func_0020C300();
        pop_vu_register_states(1);
        break;
    }
}
