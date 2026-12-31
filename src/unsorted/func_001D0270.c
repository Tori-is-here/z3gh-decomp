#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Character {
    u8 unknown_0000[0x40];
    f32 position[4];
    u8 unknown_0050[0x1304];
    struct Character *opponent;
    u8 unknown_1358[0x44C];
    s32 yaw;
    s32 pitch;
} Character;
typedef struct Placement {
    f32 z;
    f32 y;
    f32 x;
    u32 flags;
    s32 character;
} Placement;
typedef struct Command { u8 unknown_00[0x2C]; Placement *placement; } Command;
typedef struct Battle {
    u8 unknown_0000[0x8974];
    Character *characters[2];
    u8 unknown_897C[0x24];
    f32 origin[4];
} Battle;
extern Battle *g_render_data_base;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern f32 query_collision_height(f32, f32, s32);
extern void save_vu_matrix_and_load_optional(const void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void func_0013BFB0(s32);
extern void apply_character_animation_constraint_transform(void *, u32);
static inline Character *get_character(s32 number)
{
    return g_render_data_base->characters[number];
}
static inline f32 *get_origin(void)
{
    Battle *battle = g_render_data_base;
    return battle->origin;
}
s32 func_001D0270(void *task, Command *command)
{
    f32 offset[4];
    f32 position[4];
    Placement *placement = command->placement;
    u32 flags = placement->flags;
    Character *character = get_character(placement->character);
    f32 z = placement->z;
    f32 y = placement->y;
    f32 x = placement->x;

    offset[3] = 1.0f;
    offset[2] = z;
    offset[1] = y;
    offset[0] = x;
    switch (flags & 0xF0000) {
    case 0:
        vu_clear(position);
        if (!(flags & 0x1000000))
            position[1] = query_collision_height(x, z, 0);
        break;
    case 0x10000:
        vu_copy(position, get_origin());
        break;
    case 0x20000:
        vu_copy(position, character->position);
        save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
        rotate_loaded_vu_matrix_pair_about_y(character->yaw);
        func_0013BFB0(character->pitch);
        vu_transform_direction(offset, offset);
        vu_restore_transform();
        break;
    case 0x30000:
        vu_copy(position, character->opponent->position);
        save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
        rotate_loaded_vu_matrix_pair_about_y(character->opponent->yaw);
        func_0013BFB0(character->opponent->pitch);
        vu_transform_direction(offset, offset);
        vu_restore_transform();
        break;
    }
    vu_copy(character->position, position);
    vu_add(character->position, character->position, offset);
    apply_character_animation_constraint_transform(character, -1);
    return 1;
}
