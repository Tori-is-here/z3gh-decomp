#include "m2c_prelude.h"
typedef struct Actor Actor;

struct Actor {
    u8 unknown0000[0xB88];
    u8 *motion;
    u8 unknown0B8C[0x120];
    s16 state;
    u8 unknown0CAE[0x22];
    u8 constraint[0x66C];
    s8 is_hidden;
    u8 unknown133D[0x47F];
    f32 heading;
    u8 unknown17C0[0x83E];
    s8 unknown1FFE;
    u8 unknown1FFF[0x31];
};

typedef struct {
    u8 unknown0000[0x830];
    Actor actors[4];
    u8 unknown88F0[0x28];
    s32 count;
    Actor *order[4];
    s32 is_paused;
    u8 unknown8930[0x86];
    s8 turn;
    u8 unknown89B7[0x137];
    s8 has_contact;
} RenderData;

typedef void (*ActorCallback)(Actor *);
extern RenderData *g_render_data_base;
extern const ActorCallback D_0041FC70[];
extern void update_character_animation_pair_state(Actor *);
extern void func_001E4E20(void);
extern void func_001E48C0(Actor *);
extern void func_001C5DD0(Actor *, Actor *);
extern void apply_character_motion_contact_displacement(Actor *);
extern void update_character_animation_heading(Actor *, f32, s32);
extern void build_character_animation_matrix(Actor *, u8 *);
extern void func_001DD8F0(Actor *);
extern void func_001DD7D0(Actor *);
extern void func_001DD0D0(Actor *);
extern void install_character_transform_resource_context(u8 *);
extern void copy_motion_primary_to_alternate(u8 *);
extern void apply_character_animation_constraint_transform(Actor *, s32);
extern void apply_masked_motion_matrix_offsets(void *, s32);
extern void func_001D9D30(Actor *);
extern void func_001D9970(Actor *);
extern void func_001C4B70(Actor *);

void func_001C7290(void)
{
    RenderData *data = g_render_data_base;
    Actor *actors = data->actors;
    s32 i;
    s32 k;
    s32 j;
    s32 l;
    s32 m;
    s32 n;

    if (data->is_paused != 0)
        return;
    for (i = 0; i < data->count; i++) {
        Actor *actor = data->order[i];

        D_0041FC70[actor->state](actor);
        if (actor->is_hidden == 0)
            D_0041FC70[45](actor);
    }
    update_character_animation_pair_state(g_render_data_base->order[0]);
    update_character_animation_pair_state(g_render_data_base->order[1]);
    func_001E4E20();
    func_001E48C0(g_render_data_base->order[0]);
    func_001E48C0(g_render_data_base->order[1]);
    if (data->has_contact != 0) {
        for (k = 0; k < data->count; k++) {
            Actor *actor = data->order[k];

            for (j = 0; j < data->count; j++) {
                Actor *other = data->order[j];

                if (j != k)
                    func_001C5DD0(actor, other);
            }
        }
        apply_character_motion_contact_displacement(g_render_data_base->order[0]);
        apply_character_motion_contact_displacement(g_render_data_base->order[1]);
    }
    for (l = 0; l < data->count; l++) {
        Actor *actor = data->order[l];

        update_character_animation_heading(actor, actor->heading, 0);
        build_character_animation_matrix(actor, 0);
        func_001DD8F0(actor);
        func_001DD7D0(actor);
        install_character_transform_resource_context(actor->motion);
        copy_motion_primary_to_alternate(actor->motion);
        if (actor->unknown1FFE == 0)
            func_001DD0D0(actor);
    }
    for (m = 0; m < data->count; m++) {
        Actor *actor = &actors[m];

        apply_character_animation_constraint_transform(actor, -1);
        if (actor->is_hidden == 0)
            apply_masked_motion_matrix_offsets(actor->constraint, -1);
        func_001D9D30(actor);
        func_001D9970(actor);
    }
    for (n = 0; n < data->count; n++)
        func_001C4B70(&actors[n]);
    data->turn = (data->turn + 1) % g_render_data_base->count;
}
