#include "m2c_prelude.h"

typedef struct Record {
    u8 unknown_00[0x24];
    f32 y;
} Record;

typedef struct Assets {
    u8 unknown_00[0x1C];
    void **timelines;
} Assets;

typedef struct Choice {
    s32 mode;
    s32 unknown_04;
    void *descriptor;
} Choice;

typedef struct Menu {
    u8 unknown_00[0x30];
    Choice choice;
} Menu;

typedef struct Track {
    s32 number;
    s32 unknown_04;
    s32 frame;
} Track;

typedef struct Scene {
    u8 unknown_000[0x28];
    void *textures;
    void *portraits;
    void *archive;
    Assets *assets;
    u8 unknown_038[8];
    Menu *menu;
    s32 unknown_044;
    s32 unknown_048;
    s32 mode;
    u8 unknown_050[8];
    s32 score;
    u8 unknown_05C[0x18];
    void *model;
    u8 unknown_078[0x1E4];
    Track track;
} Scene;

extern Scene *D_00428554;
extern void *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern s8 D_0057E940[];
extern u8 g_mode_vu_render_state_context_003A7000[];
extern Record *acquire_render_record_buffer(void *, f32);
extern void compute_projection_scale_and_apply_view(void *, void *, f32);
extern void configure_view_projection_state(void *, f32, f32);
extern void dispatch_descriptor_record_phase_callbacks(void *);
extern void enqueue_render_graph_record(Record *, s32);
extern void fill_default_view_projection_parameters(void *);
extern void func_0020C4E0(void *);
extern s32 func_00289660(void);
extern s32 func_00289690(void);
extern void func_002896C0(void);
extern void func_00305B90(void);
extern void func_00306070(void *);
extern void func_0030C180(void *);
extern void initialize_identity_matrix(void *);
extern void initialize_view_transform_parameters(void *);
extern void initialize_vu_matrix_state_stack(void);
extern void pop_vu_register_states(s32);
extern void prepare_and_render_timeline_record(void *, f32);
extern void push_vu_register_state(void *);
extern void queue_zbuf_register_update(s32, s32);
extern void render_record_if_active(Record *);
extern void save_vu_matrix_and_load_optional(void *);
extern void set_resource_translation_context(void *, s32);
extern void transform_four_vectors_with_two_global_matrices(s32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void render_timeline(Track *track, Assets *assets, s32 number)
{
    prepare_and_render_timeline_record(assets->timelines[number], track->frame * D_0042803C);
}

static inline void draw_model(void *textures)
{
    queue_zbuf_register_update(0, 0);
    func_00306070(D_00428554->model);
    queue_zbuf_register_update(0, 1);
    use_textures(textures, 0x11406000);
}

static inline void copy_matrix(void)
{
    asm volatile {
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
}

static inline void draw_portrait(Choice *choice)
{
    f32 transform[16];
    f32 projection[24];

    initialize_view_transform_parameters(transform);
    fill_default_view_projection_parameters(projection);
    configure_view_projection_state(projection, 0.0f, 0.0f);
    save_vu_matrix_and_load_optional(0);
    compute_projection_scale_and_apply_view(projection, transform, 480.0f);
    func_0020C4E0(0);
    transform_four_vectors_with_two_global_matrices(0);
    copy_matrix();
    use_textures(D_00428554->portraits, 0x11407000);
    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    dispatch_descriptor_record_phase_callbacks(choice->descriptor);
    pop_vu_register_states(1);
}

static inline void draw_overlay(Choice *choice, Assets *assets, void *textures, Track *track)
{
    s32 count;
    s32 number;
    Record *digit;
    Record *panel;

    use_textures(textures, 0x11406000);
    panel = acquire_render_record_buffer(assets->timelines[13], track->frame * D_0042803C);
    render_record_if_active(panel);
    if (func_00289660() != 0 && choice->mode > 2)
        number = 0;
    else
        number = D_00428554->score - func_00289690();
    count = 0;
    do {
        digit = acquire_render_record_buffer(assets->timelines[count + 16], number % 10);
        digit->y = panel->y;
        render_record_if_active(digit);
        enqueue_render_graph_record(digit, 1);
        count++;
        number /= 10;
    } while (number != 0);
    if (count > 3) {
        digit = acquire_render_record_buffer(assets->timelines[22], 0.0f);
        digit->y = panel->y;
        render_record_if_active(digit);
        enqueue_render_graph_record(digit, 1);
    }
    enqueue_render_graph_record(panel, 1);
    render_timeline(track, assets, 23);
    func_002896C0();
}

void func_00306530(void *task)
{
    Choice *choice;
    void *textures;
    Track *track;
    Assets *assets;
    u16 is_second;

    initialize_vu_matrix_state_stack();
    initialize_identity_matrix(0);
    choice = &D_00428554->menu->choice;
    func_0030C180(task);
    is_second = D_0057E940[0] == 1;
    assets = D_00428554->assets;
    textures = D_00428554->textures;
    use_textures(textures, 0x11406000);
    queue_zbuf_register_update(0, 1);
    track = &D_00428554->track;
    switch (D_00428554->mode) {
    case 1:
        render_timeline(track, assets, 34);
        if (is_second) {
            render_timeline(track, assets, 44);
            render_timeline(track, assets, 45);
            func_00305B90();
            render_timeline(track, assets, 42);
            render_timeline(track, assets, 43);
        } else {
            render_timeline(track, assets, 44);
            render_timeline(track, assets, 45);
            draw_model(textures);
            render_timeline(track, assets, 42);
            render_timeline(track, assets, 43);
        }
        render_timeline(track, assets, 37);
        render_timeline(track, assets, 38);
        render_timeline(track, assets, 39);
        break;
    case 2:
        render_timeline(track, assets, 27);
        render_timeline(track, assets, 26);
        if (is_second)
            func_00305B90();
        else
            draw_model(textures);
        render_timeline(track, assets, 30);
        render_timeline(track, assets, 31);
        break;
    }
    if (D_00428554->mode == 2)
        draw_portrait(choice);
    if (is_second)
        draw_overlay(choice, assets, textures, track);
    queue_zbuf_register_update(0, 0);
}
