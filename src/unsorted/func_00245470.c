#include "m2c_prelude.h"
typedef struct Request {
    f32 position[4];
    f32 direction[4];
    s32 side;
    u8 unknown_24[8];
    s32 kind;
    s16 texture;
    s16 model;
    s16 mask;
} Request;
typedef struct Bank {
    u8 unknown_00[0xC];
    s32 first;
    u8 unknown_10[4];
    void *models[48];
    void *masks[52];
} Bank;
typedef struct EffectData {
    u8 unknown_00[0x20];
    void *texture;
    void *mask;
    u32 address;
    u8 unknown_2C[0x24];
} EffectData;
typedef struct Effect {
    u8 unknown_00[8];
    void (*render)();
    void (*retire)();
    void *resource;
    u8 unknown_14[0xC];
    EffectData data;
} Effect;
typedef struct Row { u8 unknown_00[0x50]; f32 rotation[4]; u8 unknown_60[0x20]; } Row;
typedef struct Actor { u8 unknown_0000[0xB9C]; s32 action; u8 unknown_0BA0[0x1490]; } Actor;
typedef struct Render { u8 unknown_0000[0x830]; Actor actors[4]; } Render;
extern Row *D_00427A54;
extern Bank *D_00427A58;
extern Render *g_render_data_base;
extern Effect *func_00217720(s16, s16);
extern void func_00214940();
extern void func_00214B00();
extern void *memset(void *, s32, u32);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern void func_0020C160(void *, void *);
extern void func_0020C030(void *, f32 *, s32);
extern f32 normalize_vector3_in_place(void *);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
static inline void *get_model(s32 side, s32 number)
{
    Bank *bank = &D_00427A58[side];

    return bank->models[bank->first + number];
}
static inline void *get_mask(s32 side, s32 number)
{
    Bank *bank = &D_00427A58[side];

    return bank->masks[bank->first + number];
}
static inline u32 get_flags(s32 kind, s32 side)
{
    switch (kind) {
    case 1:
        if (side != 0)
            return 0x4000020;
        else
            return 0x4000010;
    case 2:
        if (side != 0)
            return 0x4000008;
        else
            return 0x4000004;
    case 4:
        if (side != 0)
            return 0x400020;
        else
            return 0x400010;
    case 8:
        return 0x400008;
    case 0x10:
        return 0x4000002;
    case 0x400:
        return 0x4000040;
    case 0x800:
        if (side != 0)
            return 0x4000100;
        else
            return 0x4000080;
    }
    return 0;
}
static inline void set_direction(Effect *effect, f32 *direction, f32 *forward)
{
    f32 rotation[4];

    if ((s32)direction) {
    normalize_vector3_in_place(direction);
    build_half_angle_quaternion(rotation, forward, direction);
    func_0020C030(effect->resource, rotation, 0);
    }
}
static inline EffectData *clear_data(Effect *effect)
{
    EffectData *data = &effect->data;

    memset(data, 0, sizeof(EffectData));
    return data;
}
void func_00245470(Request *request)
{
    s32 side = request->side;
    Actor *actor = &g_render_data_base->actors[side];
    Row *row = &D_00427A54[side];
    f32 forward[4] = {0.0f, 1.0f, 0.0f, 1.0f};
    Effect *effect = func_00217720(side, request->kind);
    EffectData *data;

    if (effect == 0)
        return;
    effect->render = func_00214940;
    effect->retire = func_00214B00;
    data = clear_data(effect);
    effect->resource = create_ordered_resource_record_with_children(get_model(side, request->model), get_flags((s16)request->kind, side), 0);
    if (effect->resource == 0)
        return;
    func_0020C160(effect->resource, request);
    set_direction(effect, request->direction, forward);
    if ((actor->action == 0 && request->kind == 0x800) || (actor->action == 0x5B && request->kind == 0x800))
        func_0020C030(effect->resource, row->rotation, 0);
    data->texture = get_model(side, request->texture);
    data->address = 0x3006000 + side * 0x600 + request->texture * 0x30;
    if (request->mask > 0) {
        data->mask = get_mask(side, request->mask);
        return;
    }
    data->mask = 0;
}
