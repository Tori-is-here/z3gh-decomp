#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Archive {
    u8 unknown_00[0x1C];
    void **timelines;
} Archive;

typedef struct Panel {
    u8 unknown_00[0x30];
    f32 x;
    f32 y;
} Panel;

typedef struct Track {
    s32 timeline;
    s32 unknown_04;
    s32 frame;
    u8 unknown_0C[0x54];
} Track;

typedef struct Option {
    u8 unknown_00[6];
    u8 is_visible;
    u8 unknown_07;
    s16 icon;
    u8 unknown_0A[0xA];
} Option;

typedef struct Character {
    u8 unknown_00[0xC];
    s32 number;
} Character;

typedef struct Model {
    Character *character;
} Model;

typedef struct Placement {
    f32 x, y, z, scale;
    s32 pitch, yaw, roll;
} Placement;

typedef struct Record {
    u8 unknown_00[0x18];
    s16 priority;
} Record;

typedef struct Settings {
    u8 unknown_0000[0x6250];
    s8 cursors[2];
    s8 count_shift;
} Settings;

typedef struct Scene {
    u8 unknown_000[0x24];
    void *texture;
    u8 unknown_028[8];
    Archive *archive;
    u8 unknown_034[0x10];
    Panel *panel;
    u8 unknown_048[0x2C];
    Model *models[2];
    Track tracks[2];
    u8 unknown_13C[0x30];
    Track graph;
    u8 unknown_1CC[0x120];
    Option options[8];
} Scene;

extern Scene *D_00428554;
extern f32 D_00411CE0[];
extern f32 D_0042803C;
extern void *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_00427EB8;
extern s8 D_00584B92[];
extern Settings D_0057E940;
extern const Placement D_00411300[][2];
extern f32 D_00427980;
extern f32 D_00427DE8;
extern f32 D_00427DF0[2];
extern void set_resource_translation_context(void *, s32);
extern void queue_zbuf_register_update(s32, s32);
extern void push_render_state_record(const void *);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(f32 *);
extern void prepare_and_render_timeline_record(void *, f32);
extern void func_0030A8F0(void);
extern void func_0030A160(s32);
extern void func_00309150(s32);
extern void func_003092B0(s32);
extern void func_00309A10(Option *);

static inline void select_resources(void *data, s32 base)
{
    D_004282F8 = data;
    D_00428300 = base;
    D_004282FC = 0;
    set_resource_translation_context(data, base);
    D_00427EB8 = 0;
}

extern void func_00309840(void);
extern void initialize_vu_matrix_state_stack(void);
extern void initialize_identity_matrix(void *);
extern void initialize_view_transform_parameters(void *);
extern void fill_default_view_projection_parameters(void *);
extern void configure_view_projection_state(void *, f32, f32);
extern void compute_projection_scale_and_apply_view(void *, void *, f32);
extern void transform_four_vectors_with_two_global_matrices(s32);
extern void initialize_shared_render_vector_state(void);
extern void update_derived_render_direction(f32 *);
extern void mask_and_set_render_feature_flags(s32, s32);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void compose_vu_translation_from_three_axes(f32, f32, f32);
extern void scale_active_vu_matrix_xyz_from_scalars(f32, f32, f32);
extern void func_0013BFB0(s32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void func_0013C200(s32);
extern void func_002A4150(Model *, f32);
extern void func_00134600(s32, s32);
extern Record *acquire_render_record_buffer(void *, f32);
extern void func_00304780(Record *, void *, s32, s32);
extern void render_record_if_active();
extern void enqueue_render_graph_record(Record *, s32);

static inline void render_track(Archive *archive, Track *track)
{
    prepare_and_render_timeline_record(archive->timelines[track->timeline], track->frame * D_0042803C);
}

static inline void render_timeline(Archive *archive, s32 number, Track *track)
{
    prepare_and_render_timeline_record(archive->timelines[number], track->frame * D_0042803C);
}

void func_0030C3C0(void)
{
    Archive *archive = D_00428554->archive;
    void *texture = D_00428554->texture;
    f32 offset[4];
    s32 i;
    s32 j;
    s32 k;
    Panel *panel;
    Track *track;
    f32 transform[16];
    f32 projection[24];
    f32 direction[4];

    panel = D_00428554->panel;
    offset[0] = panel->x;
    offset[1] = panel->y;
    offset[2] = 0.0f;
    vu_negate(offset, offset);
    select_resources(texture, 0x11405000);
    queue_zbuf_register_update(0, 1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    apply_render_position_vector(D_00411CE0);
    render_track(archive, &D_00428554->tracks[0]);
    func_0030A8F0();
    render_track(archive, &D_00428554->tracks[1]);
    func_0030A160(D_00584B92[0]);
    func_00309150(1);
    func_003092B0(1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    apply_render_position_vector(offset);
    for (i = 0; i < 1 << D_00584B92[0]; i++) {
        Option *option = &D_00428554->options[i];

        if (option->is_visible)
            func_00309A10(option);
    }
    pop_render_state_record();
    func_00309840();
    pop_render_state_record();
    push_render_state_record(0);
    load_default_render_state_record(0);
    apply_render_position_vector(D_00411CE0);
    prepare_and_render_timeline_record(archive->timelines[166], 0.0f);
    track = &D_00428554->graph;
    render_timeline(archive, 147, track);
    render_timeline(archive, 150, track);
    render_timeline(archive, 153, track);
    render_timeline(archive, 156, track);
    render_timeline(archive, 157, track);
    render_timeline(archive, 158, track);
    render_timeline(archive, 159, track);
    queue_zbuf_register_update(0, 0);
    initialize_vu_matrix_state_stack();
    initialize_identity_matrix(0);
    initialize_view_transform_parameters(transform);
    fill_default_view_projection_parameters(projection);
    configure_view_projection_state(projection, 0.0f, 0.0f);
    compute_projection_scale_and_apply_view(projection, transform, 480.0f);
    transform_four_vectors_with_two_global_matrices(0);
    initialize_shared_render_vector_state();
    direction[2] = 1.0f;
    direction[3] = 1.0f;
    direction[0] = 0.0f;
    direction[1] = 0.0f;
    update_derived_render_direction(direction);
    D_00427980 = 0.08f;
    mask_and_set_render_feature_flags(-1, 4);
    for (j = 0; j < 2; j++) {
        const Placement *placement = &D_00411300[D_00428554->models[j]->character->number][j];

        push_vu_register_state(0);
        compose_vu_translation_from_three_axes(placement->x * D_00427DF0[j], placement->y + D_00427DE8,
                                               placement->z);
        scale_active_vu_matrix_xyz_from_scalars(placement->scale, placement->scale, placement->scale);
        func_0013BFB0(placement->pitch);
        rotate_loaded_vu_matrix_pair_about_y(placement->yaw);
        func_0013C200(placement->roll);
        func_002A4150(D_00428554->models[j], 1.0f);
        pop_vu_register_states(1);
    }
    initialize_shared_render_vector_state();
    func_00134600(0, 0);
    select_resources(texture, 0x11405000);
    queue_zbuf_register_update(0, 1);
    render_timeline(archive, 160, track);
    render_timeline(archive, 163, track);
    for (k = 0; k < 2; k++) {
        Record *panel_record;
        Record *icon;

        panel_record =
            acquire_render_record_buffer(archive->timelines[k ? 105 : 103], track->frame * D_0042803C);
        icon = acquire_render_record_buffer(
            archive->timelines[D_00428554->options[D_0057E940.cursors[k]].icon + 109], 0.0f);
        panel_record->priority = icon->priority;
        func_00304780(panel_record, texture, panel_record->priority, k ? 20 : 12);
        render_record_if_active();
        enqueue_render_graph_record(icon, 1);
        enqueue_render_graph_record(panel_record, 1);
    }
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
}
