#include "m2c_prelude.h"
#include "vu_inline.h"
#include "projection_scale.h"
#include "vector4.h"

#define PI 3.1415927f

typedef struct Track {
    s32 unknown_00[2];
    s32 length;
    s32 unknown_0C;
} Track;

typedef struct Scene {
    u8 unknown_00[0x14];
    Track *tracks;
} Scene;

typedef struct Camera {
    u8 unknown_00[0x34];
    Scene *scene;
} Camera;

typedef struct Render {
    u8 unknown_0000[0x60];
    u8 view[0x17C];
    f32 frame;
    u8 unknown_01E0[0x20];
    Camera camera;
    u8 unknown_0238[0x86F8];
    f32 speed;
    u8 unknown_8934[0x81];
    s8 is_drawn;
} Render;

typedef struct Cut {
    s32 track;
    s32 clip;
    f32 frame;
    s32 unknown_0C;
    f32 start;
    f32 length;
    s32 count;
} Cut;

typedef struct Task {
    u8 unknown_00[0x30];
    Cut cut;
} Task;

typedef struct Viewport {
    s8 a, b, c, d;
    s16 x, y, width, height;
    u32 frame;
    u32 depth;
} Viewport;

typedef struct Motion {
    Vector4 eye, aim;
    s32 is_enabled;
    s32 kind;
    s32 variant;
    s32 unknown_2C;
    s32 flags;
    Scene *scene;
    s32 clip;
    f32 start_frame;
    f32 frame_count;
    f32 blend;
} Motion;

typedef struct Record {
    u8 unknown_00[0x14];
    void (*draw)(struct Record *);
    u32 unknown_18[2];
    u32 flags;
    struct Record *next;
} Record;

extern Render *g_render_data_base;
extern Record *D_004D2654[];
extern Record D_004D26E0;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern f32 D_0042808C, D_00428090, D_004280AC, D_004280B0;
extern u32 D_004280F8, D_00428114;
extern const char D_00420EA8[];
extern f32 sinf(f32);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void release_pool_block(void *);
extern void configure_view_projection_state(void *, f32, f32);
extern int enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
extern void func_0012EB40(f32, ViewTransformRecord *, Scene *, s32);
extern void func_0012FD00(void);
extern void func_00130630(void *, s32, void *, s32);
extern void func_00130A00(void *, s32, void *);
extern void func_00130E20(Viewport *, const f32 *);
extern u32 func_001312E0(u32, u32, u32, void *);
extern void func_00134600(s32, s32);
extern void func_001AA3A0(s32, Motion *);
extern void func_001AA3D0(void);
extern void func_002D7DD0(void *, f32, f32);
extern Scene *get_collision_mode_dependent_scene_value(void);
extern void pop_vu_register_states(s32);
extern void push_vu_register_state(void *);
extern void queue_zbuf_register_update(u32, u32);
extern void retire_tcb_record(Task *);
extern void save_vu_matrix_and_load_optional(void *);
extern void transform_four_vectors_with_two_global_matrices(void *);
extern s32 update_render_state_token_pair(s32, u32);

static inline void draw_solid_records(void)
{
    Record *record = D_004D2654[0];

    queue_zbuf_register_update(2, 0);
    while (record != &D_004D26E0) {
        if (record->draw && !(record->flags & 0x880F))
            record->draw(record);
        record = record->next;
    }
}

static inline void draw_blended_records(void)
{
    Record *record;

    queue_zbuf_register_update(2, 1);
    record = D_004D2654[0];
    while (record != &D_004D26E0) {
        if (record->draw && (record->flags & 0x800))
            record->draw(record);
        record = record->next;
    }
    queue_zbuf_register_update(2, 0);
}

static inline f32 get_speed(void)
{
    return g_render_data_base->speed;
}

static inline Scene *get_scene(Camera *camera)
{
    return camera->scene;
}

static inline void limit_frame(Cut *cut, Camera *camera)
{
    f32 last = get_scene(camera)->tracks[cut->track].length - 1.0f;

    if (!(cut->frame <= last))
        cut->frame = last;
}

/* Fades from one camera cut into the next: the old view is drawn to the side and laid over the new one. */
void func_001F94C0(Task *task)
{
    Cut *cut = &task->cut;
    Camera *camera;
    f32 time;
    f32 alpha;
    void *block;
    u32 tokens;

    cut->count++;
    time = cut->count * get_speed();
    if (time < cut->start)
        return;
    if (cut->frame == 0.0f) {
        Motion motion;

        cut->frame = g_render_data_base->frame - get_speed();
        motion.kind = 7;
        motion.is_enabled = 1;
        motion.flags = 0;
        motion.clip = cut->clip;
        motion.start_frame = 0.0f;
        motion.blend = 1.0f;
        motion.scene = g_render_data_base->camera.scene;
        vu_clear(&motion.aim);
        func_001AA3A0(1, &motion);
    }
    g_render_data_base->is_drawn = 1;
    if (!(time <= cut->start + cut->length))
        retire_tcb_record(task);
    camera = &g_render_data_base->camera;
    camera->scene = get_collision_mode_dependent_scene_value();
    alpha = sinf(PI * ((time - cut->start) / cut->length / 2.0f));
    {
        u64 test;
        ViewTransformRecord view;
        Vector4 color = {1.0f, 1.0f, 1.0f, 1.0f};
        f32 matrix[4][4];
        u32 state = 0x30000;
        Viewport viewport = {0, 0, 1, 1};

        viewport.x = D_0042808C;
        viewport.y = D_00428090;
        viewport.width = D_004280AC;
        viewport.height = D_004280B0;
        viewport.frame = D_00428114 >> 13;
        viewport.depth = D_004280F8 >> 13;
        func_00130E20(&viewport, 0);
        func_00134600(0, 0);
        func_00130E20(0, 0);
        func_00134600(0, 0);
        push_vu_register_state(0);
        vu_load_transform(g_mode_vu_render_state_context_003A7000);
        limit_frame(cut, camera);
        func_0012EB40(cut->frame, &view, camera->scene, cut->track);
        cut->frame += g_render_data_base->speed;
        save_vu_matrix_and_load_optional(0);
        compute_projection_scale_and_apply_view((ProjectionScaleOutput *)g_render_data_base, &view, 480.0f);
        vu_store_transform(matrix);
        vu_restore_transform();
        configure_view_projection_state(g_render_data_base, 0.0f, 0.0f);
        transform_four_vectors_with_two_global_matrices(matrix);
        draw_solid_records();
        func_0012FD00();
        draw_blended_records();
        block = allocate_pool_block((u32)(4.0f * (D_0042808C * D_00428090)), 0, D_00420EA8, 925);
        func_00130630(block, 0, 0, 1);
        func_00134600(0, 0);
        func_00130E20(&viewport, 0);
        func_00134600(0, 0);
        vu_load_transform(g_mode_vu_render_state_context_003A7000);
        func_001AA3D0();
        configure_view_projection_state(g_render_data_base, 0.0f, 0.0f);
        transform_four_vectors_with_two_global_matrices(g_render_data_base->view);
        draw_solid_records();
        func_0012FD00();
        draw_blended_records();
        pop_vu_register_states(1);
        test = 0x80;
        tokens = func_001312E0(0, 0, 0, &test);
        func_00130E20(0, 0);
        func_00130A00(block, 0, 0);
        state = update_render_state_token_pair(2, state);
        queue_zbuf_register_update(2, 1);
        color.v[3] = alpha;
        enqueue_dma_transfer(0, 1, 1, 0, 0, tokens & 0xFFFFFFF, 6, 0);
        func_002D7DD0(&color, 0.0f, 0.0f);
        update_render_state_token_pair(2, state);
        queue_zbuf_register_update(2, 0);
        release_pool_block(block);
    }
}
