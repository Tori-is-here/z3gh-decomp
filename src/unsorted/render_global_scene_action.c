#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Object { u8 unknown_000[0x408]; f32 *matrix; } Object;
typedef struct Item { Object *object; } Item;
typedef struct ItemList { u8 unknown_00[8]; Item *item; } ItemList;
typedef struct Action { u8 unknown_00[0x10]; ItemList *list; } Action;
typedef struct Scene { u8 unknown_00[0x1C]; u8 *resource; } Scene;
typedef struct Camera { f32 position[4]; u8 unknown_10[0x24]; f32 angle; } Camera;
typedef struct Render { u8 unknown_000[0x264]; Camera *camera; } Render;
typedef struct View { f32 position[4]; f32 scale; f32 scale_squared; } View;
typedef struct Basis { f32 matrix[4][4]; f32 scaled[3][4]; f32 scales[4]; } Basis;
typedef struct RenderState { u8 unknown_00[0x4C]; Object *object; u8 unknown_50[8]; s32 unknown_58; u8 unknown_5C[0x34]; } RenderState;
extern Scene *D_004D27C0[];
extern Render *g_render_data_base;
extern s32 D_00427EB8;
extern f32 D_00427980;
extern void set_resource_translation_context(u8 *, s32);
extern void set_render_control_flag_0x80(s32);
extern void save_vu_matrix_and_load_optional(const void *);
extern void build_transform_scene_matrix_vectors(void *, void *, s32);
extern void set_render_context_mode(s32);
extern void write_render_scaled_basis(void *, void *, void *);
extern void update_render_context_slot(s32, s32, void *, void *);
extern f32 scale_angle_by_distance(const f32 *, const f32 *, f32);
extern void func_001F6BE0(Action *);
extern void func_001F6B60(Action *);
extern void prepare_resource_transform_matrix(Object *);
extern void set_global_float_quad(f32, f32, f32, f32);
extern void update_render_state_words(s32, s32, s32, s32, s32);
extern s64 update_render_value_pair_a(s32, s64);
extern s32 process_resource_transform_object(const void *);
extern u8 *allocate_scene_render_state_record(RenderState *);
extern void render_scene_resource_with_callback(u8 *, void (*)());
extern void func_001FCDA0();
static inline void select_resource(u8 *resource, s32 id)
{
    if (resource != 0) {
        D_00427EB8 = 0;
        set_resource_translation_context(resource, id);
    }
}
static inline void set_view(View *view, f32 scale)
{
    view->scale = scale;
    view->scale_squared = view->scale * view->scale;
}
void render_global_scene_action(Action *action)
{
    View view;
    Basis basis;
    f32 position[4];
    RenderState state;
    Item *item;
    Camera *camera;
    s32 i;
    f32 (*row)[4];

    select_resource(D_004D27C0[0]->resource, 0x2001000);
    item = action->list->item;
    set_render_control_flag_0x80(0);
    set_view(&view, 2.0f);
    save_vu_matrix_and_load_optional(item->object->matrix);
    vu_store_position(position);
    vu_restore_transform();
    vu_copy(view.position, position);
    build_transform_scene_matrix_vectors(basis.matrix, &view, 0x100);
    set_render_context_mode(1);
    write_render_scaled_basis(basis.matrix, basis.scaled, basis.scales);
    for (i = 0, row = basis.matrix; i < 4; i++, row++)
        update_render_context_slot(i, 1, row, row + 4);
    camera = g_render_data_base->camera;
    D_00427980 = camera != 0 ? scale_angle_by_distance(position, camera->position, camera->angle) : D_00427980;
    func_001F6BE0(action);
    prepare_resource_transform_matrix(item->object);
    set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
    update_render_state_words(0x20000000, 0, 0, 0x20000000, 0);
    update_render_value_pair_a(1, 0x42);
    process_resource_transform_object(item->object);
    update_render_value_pair_a(1, 0x44);
    update_render_state_words(0, 0x20000000, 0, 0, 0);
    func_001F6B60(action);
    set_global_float_quad(0.0f, 0.0f, 0.0f, 1.0f);
    update_render_state_words(0x3C00000, 0, 0, 0x400000, 0);
    update_render_state_words(0x700, 0, 0, 0x200, 0);
    update_render_state_words(0x10000000, 0, 0, 0x10000000, 0);
    process_resource_transform_object(item->object);
    update_render_state_words(0, 0x3C00000, 0, 0, 0);
    update_render_state_words(0, 0x700, 0, 0, 0);
    update_render_state_words(0, 0x10000000, 0, 0, 0);
    set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
    state.object = item->object;
    state.unknown_58 = 0;
    render_scene_resource_with_callback(allocate_scene_render_state_record(&state), func_001FCDA0);
    set_render_control_flag_0x80(1);
}
