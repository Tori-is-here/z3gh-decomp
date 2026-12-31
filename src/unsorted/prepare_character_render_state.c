#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Rule { u8 unknown_00[2]; s8 animation; s8 variant; } Rule;
typedef struct Info { u16 flags; u8 unknown_02[0xB6]; } Info;
typedef struct Character {
    f32 matrix[16];
    f32 position_40[4];
    f32 position_50[4];
    f32 position_60[4];
    f32 position_70[4];
    f32 position_80[4];
    f32 position_90[4];
    u8 unknown_00A0[0x5B0];
    f32 motion[4];
    u8 unknown_0660[0x510];
    s32 animation;
    u8 unknown_0B74[0x10];
    void *resources;
    u8 unknown_0B88[0xC];
    f32 *height;
    u8 unknown_0B98[0xC];
    s32 form;
    u8 unknown_0BA8[0xFC];
    f32 speed;
    s32 time;
    u8 unknown_0CAC[8];
    s16 unknown_0CB4;
    s16 unknown_0CB6;
    u8 unknown_0CB8[5];
    s8 unknown_0CBD;
    u8 unknown_0CBE[0x696];
    struct Character *opponent;
    u8 unknown_1358[0x4C];
    s16 number;
    u8 unknown_13A6[0x3FE];
    s32 yaw;
    u8 unknown_17A8[0xA0];
    f32 ground_height;
    u8 unknown_184C[0x74];
    s32 unknown_18C0;
    u8 unknown_18C4[0x130];
    f32 unknown_19F4;
    f32 unknown_19F8;
    s32 unknown_19FC;
    s32 unknown_1A00;
    s32 unknown_1A04;
    u8 unknown_1A08[0xB2];
    s16 rule_animation;
    s16 rule_variant;
    u8 unknown_1ABE[0x53B];
    s8 is_raised;
} Character;
typedef struct Query { Character *actor; s32 unknown_04; s16 unknown_08; f32 light; } Query;
extern Info D_0058664C[];
extern u8 g_mode_vu_render_state_context_003A7000[];
extern Rule *find_character_state_pair_rule(Character *, s32);
extern u32 advance_pseudorandom_state(s32);
extern void dispatch_character_state_action(Character *, s32);
extern f32 query_collision_height(Query *, f32, f32);
extern void save_vu_matrix_and_load_optional(const void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void apply_masked_motion_matrix_offsets(void *, s32);
extern void copy_animation_state_block_to_adjacent_backup(void *);
extern void mark_character_auxiliary_resources_active(void *);
static inline u32 get_random(void)
{
    return advance_pseudorandom_state(0x20) / 10;
}
static inline void find_rule(Character *character)
{
    Rule *rule = find_character_state_pair_rule(character, -1);

    if (rule) {
        character->rule_animation = rule->animation;
        character->rule_variant = rule->variant;
    } else {
        character->rule_animation = -1;
        character->rule_variant = -1;
    }
}
static inline s32 choose_animation(Character *character)
{
    s32 animation = character->rule_animation;

    if (animation < 0) {
        s32 number;

        animation = get_random() & 1;
        number = character->number;

        if (number > -1) {
            u16 flags = D_0058664C[number].flags;

            if (flags & 0x4000)
                animation = 1;
            else if (flags & 0x1000)
                animation = 0;
        }
        animation += character->form * 2;
    }
    return animation + 0x280;
}
static inline void update_height(Character *character, s32 is_shaded)
{
    Query query;

    query.actor = character;
    query.unknown_04 = 0;
    query.unknown_08 = -1;
    character->ground_height = query_collision_height(is_shaded ? &query : 0, character->motion[0], character->motion[2]);
}
void prepare_character_render_state(Character *character)
{
    find_rule(character);
    character->animation = choose_animation(character);
    character->unknown_19F4 = 0.5f;
    character->unknown_19F8 = 0.5f;
    character->speed = 1.0f;
    character->unknown_0CB6 = 2;
    character->unknown_0CB4 = 1;
    character->unknown_19FC = 0;
    character->unknown_1A00 = 0;
    character->unknown_1A04 = 0;
    character->unknown_18C0 = 0;
    character->time = 0;
    dispatch_character_state_action(character, 0xF);
    update_height(character, 0);
    character->unknown_0CBD = 0;
    character->opponent->unknown_0CBD = 1;
    save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
    vu_translate(character->position_40);
    rotate_loaded_vu_matrix_pair_about_y(character->yaw);
    vu_store_transform(character->matrix);
    vu_restore_transform();
    apply_masked_motion_matrix_offsets(character->motion, -1);
    vu_copy(character->position_80, character->motion);
    character->position_80[1] += *character->height;
    vu_copy(character->position_60, character->motion);
    if (!character->is_raised)
        character->position_60[1] = character->position_40[1];
    else
        character->position_60[1] = character->position_40[1] + *character->height;
    copy_animation_state_block_to_adjacent_backup(character->motion);
    vu_copy(character->position_50, character->position_40);
    vu_copy(character->position_70, character->position_60);
    vu_copy(character->position_90, character->position_80);
    mark_character_auxiliary_resources_active(character->resources);
}
