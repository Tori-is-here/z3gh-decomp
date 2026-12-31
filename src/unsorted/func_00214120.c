#include "m2c_prelude.h"
#include "vu_inline.h"
typedef f32 Matrix[16];
typedef struct Pose { s32 unknown_000; void *names; u8 unknown_008[0x400]; Matrix *matrices; } Pose;
typedef struct Actor {
    u8 unknown_0000[0xB88];
    Pose *pose;
    u8 unknown_0B8C[0x7C8];
    struct Actor *opponent;
    u8 unknown_1358[0xCD8];
} Actor;
typedef struct Render { u8 unknown_000[0x60]; Matrix view; u8 unknown_0A0[0x790]; Actor actors[2]; } Render;
typedef struct Settings {
    u8 unknown_00[0x20];
    void *resources;
    void *descriptor;
    s32 resource_base;
    u8 unknown_2C[0x10];
    s16 bone_name;
    u8 unknown_3E[0xE];
    s16 is_on_opponent;
} Settings;
typedef struct Task { u8 unknown_00[0x10]; void *record; u8 unknown_14[8]; s16 side; s16 unknown_1E; u8 settings[0x50]; } Task;
extern Render *g_render_data_base;
extern s32 D_00427EB8;
extern void func_0020F100(s64, char *);
extern s32 find_motion_factory_entry(void *, const char *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void transform_vectors_with_vu_matrix(const void *);
extern void set_resource_translation_context(void *, s32);
extern void set_descriptor_context_pointer(void *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void func_0020C3C0(const void *);
extern void func_0020C300(void);
extern void dispatch_descriptor_record_phase_callbacks(void *);
static inline s32 find_bone(Actor *actor, const char *name)
{
    return find_motion_factory_entry(actor->pose->names, name);
}
static inline void get_bone_matrix(Actor *actor, s32 bone, f32 *matrix)
{
    save_vu_matrix_and_load_optional(actor);
    transform_vectors_with_vu_matrix(actor->pose->matrices[bone]);
    vu_store_transform(matrix);
    vu_restore_transform();
}
static inline void select_resources(Settings *settings)
{
    if (settings->resources != 0)
        set_resource_translation_context(settings->resources, settings->resource_base);
    if (settings->descriptor != 0)
        set_descriptor_context_pointer(settings->descriptor);
}
void func_00214120(Task *task)
{
    Settings *settings = (Settings *)task->settings;
    Actor *actor = &g_render_data_base->actors[task->side];
    Matrix matrix;
    char name[32];

    func_0020F100(((Settings *)task->settings)->bone_name, name);
    if (settings->is_on_opponent != 0) {
        s32 bone = find_bone(actor->opponent, name);

        get_bone_matrix(actor->opponent, bone, matrix);
    } else {
        s32 bone = find_bone(actor, name);

        get_bone_matrix(actor, bone, matrix);
    }
    if (task->record != 0) {
        D_00427EB8 = 0;
        settings = (Settings *)task->settings;
        select_resources(settings);
        push_vu_register_state(g_render_data_base->view);
        transform_vectors_with_vu_matrix(matrix);
        func_0020C3C0(0);
        vu_load_transform(matrix);
        dispatch_descriptor_record_phase_callbacks(task->record);
        pop_vu_register_states(1);
        func_0020C300();
    }
}
