#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Effect {
    u8 unknown_00[0x28];
    f32 speed;
    s32 joint;
    u8 unknown_30[0x28];
    s16 resource_kind;
    u8 unknown_5A[4];
    s16 resource_index;
    u8 unknown_60[0x6C];
    f32 time;
} Effect;
typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 number;
} Actor;
typedef struct Record {
    u8 unknown_00[8];
    Actor *actor;
    Effect *effect;
    f32 position[4];
    f32 previous[4];
    f32 velocity[4];
    s32 owner;
    void *node;
    u8 unknown_48[4];
    f32 time;
    s32 unknown_50;
} Record;
typedef struct Shots {
    u8 unknown_00[0x30];
    s32 owner;
} Shots;
extern Shots *D_00427A64;
extern u8 *g_render_data_base;
extern s8 D_00428074;
extern void func_0020F730(void *, Actor *, u32);
extern void func_0024DEF0(void *, void *, Actor *, Effect *, f32);
extern void scale_vector4(f32, void *, void *);
extern u8 *func_0020D630(s32, s32, s32);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);

static inline f32 get_frame_time(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return (D_00428074 != 3) ? 1.0f : 1.2f;
}

void func_0024E960(Record *record)
{
    Actor *actor = record->actor;
    Effect *effect = record->effect;
    s32 number = actor->number;
    u8 *resource;

    record->owner = D_00427A64->owner;
    record->unknown_50 = 0;
    record->time = effect->time;
    func_0020F730(record->position, actor, effect->joint);
    func_0024DEF0(record->velocity, record->position, actor, effect, 30.0f);
    vu_copy(record->previous, record->position);
    scale_vector4(effect->speed * get_frame_time(), record->velocity, record->velocity);
    resource = func_0020D630(number, effect->resource_kind, effect->resource_index);
    record->node = create_ordered_resource_record_with_children(resource, number ? 0x4000020 : 0x4000010, 0);
}
