#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Character {
    u8 unknown_0000[0x660];
    f32 center[4];
    u8 unknown_0670[0xCE0];
    s32 side;
    struct Character *opponent;
    u8 unknown_1358[0xCD8];
} Character;

typedef struct RenderData {
    u8 unknown_0000[0x264];
    f32 (*view)[4];
    u8 unknown_0268[0x5C8];
    Character characters[4];
} RenderData;

typedef struct Request {
    f32 position[4];
    u8 unknown_10[0x40];
    s16 kind;
    u8 unknown_52[8];
    s16 first_slot;
    s16 second_slot;
    u8 unknown_5E[0xA];
    s32 descriptor;
    Character *character;
    s32 flags;
    u8 unknown_74[0x10];
    f32 duration;
    u8 unknown_88[0xC];
    s16 bank;
    s16 child_bank;
    s16 extra_bank;
    u8 unknown_9A[6];
    s16 number;
    s16 child_number;
    s16 extra_number;
} Request;

typedef struct Setup {
    f32 position[4];
    f32 direction[4];
    void *resource;
    void *extra;
    s32 slot;
    u8 unknown_2C[8];
    s32 flags;
    u8 unknown_38[0xC];
    s16 descriptor;
    u8 unknown_46[2];
    s16 first_slot;
    s16 second_slot;
    u8 unknown_4C[4];
} Setup;

typedef struct Effect {
    u8 unknown_00[8];
    void (*render)(struct Effect *);
    void (*retire)(struct Effect *);
    void *children;
    u8 unknown_14[4];
    f32 duration;
    u8 unknown_1C[4];
    Setup setup;
} Effect;

extern RenderData *g_render_data_base;
extern f32 D_0042808C;
extern f32 D_004346D0[], D_004346FC[];
extern f32 D_00412610[];
extern void *create_ordered_resource_record_with_children(void *, s32, s32);
extern void func_0020C160(void *, f32 *);
extern s32 func_0020D360(s32, s32, s32);
extern void *func_0020D490(s32, s32, s32);
extern void *func_0020D630(s32, s32, s32);
extern void func_002144D0(Effect *);
extern void func_00214B00(Effect *);
extern Effect *func_00217720(s16, s16);
extern void *memset(void *, s32, u32);
extern f32 normalize_vector3_in_place(f32 *);
extern void save_vu_matrix_and_load_optional(void *);

static inline s32 get_child_flags(s16 kind, s32 side)
{
    s32 flags;

    switch (kind) {
    case 1:
        if (side)
            flags = 0x04000020;
        else
            flags = 0x04000010;
        break;
    case 2:
        if (side)
            flags = 0x04000008;
        else
            flags = 0x04000004;
        break;
    case 4:
        if (side)
            flags = 0x00400020;
        else
            flags = 0x00400010;
        break;
    case 8:
        flags = 0x00400008;
        break;
    case 0x10:
        flags = 0x04000002;
        break;
    case 0x400:
        flags = 0x04000040;
        break;
    case 0x800:
        if (side)
            flags = 0x04000100;
        else
            flags = 0x04000080;
        break;
    default:
        flags = 0;
        break;
    }
    return flags;
}

static inline s32 is_on_right(f32 *first, f32 *second)
{
    s32 result = 1;
    f32 a[4];
    f32 b[4];

    vu_copy(a, first);
    vu_copy(b, second);
    save_vu_matrix_and_load_optional(D_00412610);
    vu_transform_point(a, a);
    vu_transform_point(b, b);
    vu_restore_transform();
    a[0] = 0.5f * D_0042808C + D_004346FC[0] * (a[0] * D_004346D0[0]) / a[2];
    b[0] = 0.5f * D_0042808C + D_004346FC[0] * (b[0] * D_004346D0[0]) / b[2];
    if (a[0] < b[0])
        result = 0;
    return result;
}

/* Starts a beam effect that points to the side where the opponent stands. */
void func_00216470(Request *request)
{
    Effect *effect;
    f32 direction[4];
    s16 kind;
    Setup *setup;
    Character *character;
    f32 first[4];
    s32 side;
    f32 second[4];
    void *source;

    character = &g_render_data_base->characters[request->character->side];
    effect = func_00217720(request->character->side, request->kind);
    if (effect == 0)
        return;
    effect->render = func_002144D0;
    effect->retire = func_00214B00;
    setup = &effect->setup;
    effect->duration = request->duration;
    memset(setup, 0, sizeof(Setup));
    kind = request->kind;
    side = request->character->side;
    source = func_0020D630(side, request->child_bank, request->child_number);
    if (source != 0)
        effect->children =
            create_ordered_resource_record_with_children(source, get_child_flags(kind, side), 0);
    side = request->character->side;
    setup->resource = func_0020D630(side, request->bank, request->number);
    setup->slot = func_0020D360(side, request->bank, request->number);
    if (request->extra_number > 0)
        setup->extra = func_0020D490(side, request->extra_bank, request->extra_number);
    else
        setup->extra = 0;
    if (effect->children != 0) {
        vu_copy(setup->position, request->position);
        func_0020C160(effect->children, request->position);
        vu_copy(first, character->center);
        vu_copy(second, character->opponent->center);
        if (is_on_right(first, second))
            vu_subtract(direction, g_render_data_base->view[1], g_render_data_base->view[0]);
        else
            vu_subtract(direction, g_render_data_base->view[0], g_render_data_base->view[1]);
        normalize_vector3_in_place(direction);
        vu_copy(setup->direction, direction);
        setup->first_slot = request->first_slot;
        setup->second_slot = request->second_slot;
        setup->flags = request->flags;
        setup->descriptor = request->descriptor;
    }
}
