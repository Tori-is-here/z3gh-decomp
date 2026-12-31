#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Effect {
    u8 unknown_00[0x20];
    s16 resource_kind;
    s16 resource_index;
    u8 unknown_24[0xE];
    s16 second_kind;
    u8 unknown_34[4];
    s16 second_index;
    u8 unknown_3A[0x20];
    s16 first_kind;
    u8 unknown_5C[4];
    s16 first_index;
    u8 unknown_62[4];
    s16 third_kind;
    u8 unknown_68[4];
    s16 third_index;
    u8 unknown_6E[0x22];
    s16 last_kind;
    u8 unknown_92[6];
    s16 last_index;
} Effect;
typedef struct Actor {
    u8 unknown_0000[0xB9C];
    s32 character;
    u8 unknown_0BA0[0x7B0];
    s32 bank;
} Actor;
typedef struct Record {
    u8 unknown_00[8];
    Actor *actor;
    Effect *effect;
    u8 unknown_10[0x10];
    f32 position[4];
    u8 unknown_30[0x10];
    f32 rotation[4];
    u8 unknown_50[4];
    u8 *render_record;
    u8 unknown_58[4];
    f32 time;
} Record;
typedef struct Render {
    u8 unknown_000[0x60];
    f32 transform[4][4];
    u8 unknown_0A0[0x1C4];
    f32 *view_position;
} Render;
extern Render *g_render_data_base;
extern u8 *func_0020D630(s32, s32, s32);
extern s32 func_0020D360(s32, s32, s32);
extern u8 *func_0020D490(s32, s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void set_descriptor_context_pointer(void *);
extern void push_vu_register_state(s32);
extern void pop_vu_register_states(s32);
extern void copy_vu_matrix_stack_top_or_load(s32);
extern void func_0020C410(f32 *);
extern void func_0020C300(void);
extern void apply_quaternion_transform_to_vu_matrix(f32 *, f32 *);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);

void func_0024FE00(Record *record)
{
    f32 position[4];
    Actor *actor = record->actor;
    Effect *effect = record->effect;
    s32 bank = actor->bank;
    u8 *descriptor;
    u8 *header;

    header = func_0020D630(bank, effect->resource_kind, effect->resource_index);
    set_resource_translation_context(header, func_0020D360(bank, effect->resource_kind, effect->resource_index));
    if (actor->character == 16) {
        if (record->time < 0.5f)
            descriptor = func_0020D490(bank, effect->first_kind, effect->first_index);
        else if (record->time >= 0.5f && record->time < 0.75f)
            descriptor = func_0020D490(bank, effect->second_kind, effect->second_index);
        else if (record->time >= 0.75f && record->time < 0.9f)
            descriptor = func_0020D490(bank, effect->third_kind, effect->third_index);
        else
            descriptor = func_0020D490(bank, effect->last_kind, effect->last_index);
    } else {
        if (record->time < 0.25f)
            descriptor = func_0020D490(bank, effect->first_kind, effect->first_index);
        else if (record->time >= 0.25f && record->time < 0.5f)
            descriptor = func_0020D490(bank, effect->second_kind, effect->second_index);
        else if (record->time >= 0.5f && record->time < 0.75f)
            descriptor = func_0020D490(bank, effect->third_kind, effect->third_index);
        else
            descriptor = func_0020D490(bank, effect->last_kind, effect->last_index);
    }
    if (descriptor != 0)
        set_descriptor_context_pointer(descriptor);
    push_vu_register_state(0);
    vu_load_transform(g_render_data_base->transform);
    vu_subtract(position, g_render_data_base->view_position, record->position);
    func_0020C410(position);
    if (record->render_record != 0) {
        copy_vu_matrix_stack_top_or_load(0);
        vu_copy(position, record->position);
        position[1] -= 4.5f;
        apply_quaternion_transform_to_vu_matrix(record->rotation, position);
        dispatch_descriptor_record_phase_callbacks(record->render_record);
    }
    pop_vu_register_states(1);
    func_0020C300();
}
