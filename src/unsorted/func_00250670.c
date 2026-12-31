#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Kind {
    s16 kind;
    u8 unknown_02[4];
    s16 number;
    u8 unknown_08[4];
} Kind;

typedef struct Record {
    u8 unknown_00[0x28];
    f32 speed;
    u32 joint;
    Kind second;
    u8 unknown_3C[0x1C];
    Kind first;
    Kind third;
    u8 unknown_70[0x1E];
    s16 fourth_kind;
    u8 unknown_90[6];
    s16 fourth_number;
} Record;

typedef struct Actor {
    u8 unknown_0000[0xB9C];
    s32 character;
    u8 unknown_0BA0[0x7B0];
    s32 side;
    u8 unknown_1354[0x450];
    s16 heading;
} Actor;

typedef struct Shot {
    f32 time;
    s16 flags;
    s16 duration;
    Actor *actor;
    Record *record;
    f32 start[4];
    f32 position[4];
    f32 velocity[4];
    f32 rotation[4];
    s32 owner;
    void *effect;
    u8 unknown_58[4];
    f32 chance;
} Shot;

typedef struct State {
    u8 unknown_00[0x30];
    s32 owner;
    u8 unknown_34[0x40];
    s32 active[2];
} State;

extern State *D_00427A64;
extern u8 *g_render_data_base;
extern s8 D_00428074;
extern void func_0020F730(void *, void *, u32);
extern void func_0024DEF0(void *, void *, void *, void *, f32);
extern void scale_vector4(f32, void *, void *);
extern f32 normalize_vector3_in_place(void *);
extern u8 *func_0020D630(s32, s32, s32);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern u32 advance_pseudorandom_state(s32);
extern void motion_float_angles_to_quaternion(f32 *, f32, f32, f32);

static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return D_00428074 != 3 ? 1.0f : 1.2f;
}

/* Creates a shot: sets its speed and direction and picks one of four effects by chance. */
void func_00250670(Shot *shot)
{
    Record *record;
    s32 side;
    Actor *actor;
    void *root;

    actor = shot->actor;
    record = shot->record;
    side = actor->side;
    shot->owner = D_00427A64->owner;
    func_0020F730(shot->start, actor, record->joint);
    vu_copy(shot->position, shot->start);
    func_0024DEF0(shot->velocity, shot->start, actor, record, 30.0f);
    shot->velocity[1] += 0.5f;
    normalize_vector3_in_place(shot->velocity);
    scale_vector4(record->speed * frame_step(), shot->velocity, shot->velocity);
    shot->flags &= ~0x1000;
    shot->flags &= ~0x800;
    D_00427A64->active[side] = 1;
    shot->chance = (f32)(advance_pseudorandom_state(4) & 15) / 15.0f;
    if (actor->character == 16) {
        if (shot->chance < 0.5f)
            root = func_0020D630(side, record->first.kind, record->first.number);
        else if (!(shot->chance < 0.5f) && shot->chance < 0.75f)
            root = func_0020D630(side, record->second.kind, record->second.number);
        else if (!(shot->chance < 0.75f) && shot->chance < 0.9f)
            root = func_0020D630(side, record->third.kind, record->third.number);
        else
            root = func_0020D630(side, record->fourth_kind, record->fourth_number);
    } else {
        if (shot->chance < 0.25f)
            root = func_0020D630(side, record->first.kind, record->first.number);
        else if (!(shot->chance < 0.25f) && shot->chance < 0.5f)
            root = func_0020D630(side, record->second.kind, record->second.number);
        else if (!(shot->chance < 0.5f) && shot->chance < 0.75f)
            root = func_0020D630(side, record->third.kind, record->third.number);
        else
            root = func_0020D630(side, record->fourth_kind, record->fourth_number);
    }
    shot->effect = create_ordered_resource_record_with_children(root, side ? 0x4000020 : 0x4000010, 0);
    motion_float_angles_to_quaternion(shot->rotation, 0.0f, 3.1415927f * actor->heading / 32768.0f, 0.0f);
}
