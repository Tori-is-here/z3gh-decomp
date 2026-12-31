#include "m2c_prelude.h"

typedef struct Character {
    u8 unknown_0000[0x650];
    f32 x, y, z;
    u8 unknown_065C[0x528];
    void *resources;
    u8 unknown_0B88[0xD0C];
    f32 height;
    u8 unknown_1898[0x798];
} Character;

typedef struct Scene {
    u8 unknown_0000[0x830];
    Character characters[4];
    u8 unknown_88F0[0x28];
    s32 count;
} Scene;

typedef struct Query {
    Character *character;
    s32 unknown_04;
    s16 selector;
    f32 height;
} Query;

extern Scene *g_render_data_base;
extern const char D_00420550[], D_00420560[], D_00420570[], D_00420580[], D_00420590[];
extern void apply_character_animation_constraint_transform(Character *, s32);
extern void build_character_animation_matrix(Character *, s32);
extern void func_001C7290(void *);
extern void func_001C7740(void *);
extern void func_001C88C0(Character *, s32);
extern void func_001D9970(Character *);
extern void func_001DA3B0(void);
extern void mark_character_auxiliary_resources_active(void *);
extern void prepare_dual_context_records(s32);
extern f32 query_collision_height(f32, f32, void *);
extern void *register_tcb(void (*)(void *), s32, s32, s32, s32, const char *);
extern void release_unselected_character_render_contexts(Character *, s32);
extern void release_unselected_character_slot_requests(Character *, s32);
extern void reset_character_shot_control_runtime(void);
extern void run_character_pre_execution_task(void *);
extern void snapshot_character_animation_cached_state(Character *);
extern void snapshot_character_animation_phase_values(Character *);
extern void update_character_animation_heading(f32, Character *, s32);
extern void update_character_render_scene(void *);
extern void update_character_scene_render_fades(void *);

/* Prepares every character for a new fight and starts the tasks that run and draw them. */
void func_001CA290(void)
{
    Character *characters = g_render_data_base->characters;
    s32 i;
    s32 j;

    for (i = 0; i < g_render_data_base->count; i++) {
        func_001C88C0(&characters[i], 0);
        release_unselected_character_render_contexts(&characters[i], -1);
        release_unselected_character_slot_requests(&characters[i], -1);
    }
    for (j = 0; j < g_render_data_base->count; j++) {
        Character *character = &characters[j];
        Query query;

        update_character_animation_heading(1.0f, character, 1);
        snapshot_character_animation_phase_values(character);
        build_character_animation_matrix(character, 0);
        apply_character_animation_constraint_transform(character, -1);
        snapshot_character_animation_cached_state(character);
        mark_character_auxiliary_resources_active(character->resources);
        func_001D9970(character);
        query.character = character;
        query.unknown_04 = 0;
        query.selector = -1;
        query_collision_height(character->x, character->z, &query);
        character->height = 1.0f - query.height;
    }
    func_001DA3B0();
    reset_character_shot_control_runtime();
    register_tcb(func_001C7740, 0, 0x5000, 0x20, 0x40000002, D_00420550);
    register_tcb(run_character_pre_execution_task, 0, 0x5100, 0x20, 0x40000002, D_00420560);
    register_tcb(func_001C7290, 0, 0x5300, 0x20, 0x40000002, D_00420570);
    register_tcb(update_character_render_scene, 0, 0x3500, 0x20, 0x40000004, D_00420580);
    register_tcb(update_character_scene_render_fades, 0, 0x3580, 0x20, 0x40000004, D_00420590);
    prepare_dual_context_records(2);
}
