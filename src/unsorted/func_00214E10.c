#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 side;
    struct Actor *opponent;
} Actor;

typedef struct Request {
    Vector position;
    u8 unknown_10[0x30];
    f32 rotation[4];
    s16 kind;
    u8 unknown_52[8];
    s16 unknown_5A, unknown_5C;
    u8 unknown_5E[0xA];
    s32 unknown_68;
    Actor *actor;
    s32 unknown_70;
    s32 flags;
    s32 joint;
    u8 unknown_7C[8];
    f32 duration;
    u8 unknown_88[8];
    s16 slot;
    u8 unknown_92[2];
    s16 texture_bank, model_bank, palette_bank;
    u8 unknown_9A[6];
    s16 texture, model, palette;
} Request;

typedef struct Slot {
    Vector origin;
    Vector position;
    u8 unknown_20[0x20];
    f32 matrix[4][4];
    u8 unknown_0080[0x20C0];
} Slot;

typedef struct Body {
    u8 unknown_00[0x20];
    u8 *textures;
    u8 *palette;
    s32 context;
    s32 flags;
    u8 unknown_30[4];
    s32 unknown_34;
    u8 unknown_38[4];
    s32 joint;
    u8 unknown_40[4];
    s16 unknown_44;
    s16 slot;
    s16 unknown_48, unknown_4A;
    u8 unknown_4C[4];
} Body;

typedef struct Object {
    u8 unknown_00[8];
    void (*update)(struct Object *);
    void (*retire)(struct Object *);
    void *model;
    u8 unknown_14[4];
    f32 duration;
    u8 unknown_1C[4];
    Body body;
} Object;

extern Slot D_0051E750[];
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern s32 func_0020D360(s32, s32, s32);
extern u8 *func_0020D490(s32, s32, s32);
extern u8 *func_0020D630(s32, s32, s32);
extern void func_0020F600(void *, void *, s32, f32);
extern void func_00211BC0(s32);
extern void func_002139F0(Object *);
extern void func_00214050(Object *);
extern void func_00214AB0(Object *);
extern Object *func_00217720(s16, s16);
extern void *memset_00125858(void *, s32, u32);
extern void save_vu_matrix_and_load_optional(const void *);
extern void write_motion_matrix_from_quaternion(void *, const void *, const void *);

static inline void load_model(Object *object, Request *request)
{
    s32 side = request->actor->side;
    s16 kind = request->kind;
    u32 mask;
    u8 *model = func_0020D630(side, request->model_bank, request->model);

    if (model != NULL) {
        switch (kind) {
        case 1:
            if (side)
                mask = 0x04000020;
            else
                mask = 0x04000010;
            break;
        case 2:
            if (side)
                mask = 0x04000008;
            else
                mask = 0x04000004;
            break;
        case 4:
            if (side)
                mask = 0x00400020;
            else
                mask = 0x00400010;
            break;
        case 8:
            mask = 0x00400008;
            break;
        case 0x10:
            mask = 0x04000002;
            break;
        case 0x400:
            mask = 0x04000040;
            break;
        case 0x800:
            if (side)
                mask = 0x04000100;
            else
                mask = 0x04000080;
            break;
        default:
            mask = 0;
            break;
        }

        object->model = create_ordered_resource_record_with_children(model, mask, 0);
    }
}

static inline void load_textures(Body *body, Request *request)
{
    s32 side = request->actor->side;

    body->textures = func_0020D630(side, request->texture_bank, request->texture);
    body->context = func_0020D360(side, request->texture_bank, request->texture);
    if (request->palette > 0)
        body->palette = func_0020D490(side, request->palette_bank, request->palette);
    else
        body->palette = NULL;
}

static inline void set_matrix(s32 slot, Slot *source)
{
    f32(*matrix)[4] = D_0051E750[slot].matrix;

    save_vu_matrix_and_load_optional(matrix);
    vu_load_position(source);
    vu_store_transform(matrix);
    vu_restore_transform();
}

void func_00214E10(Request *request)
{
    s32 side = request->actor->side;
    Object *object;
    Body *body;
    Slot *slot;

    object = func_00217720(side, request->kind);
    if (object == NULL)
        return;
    object->update = func_002139F0;
    object->retire = NULL;
    if (request->duration)
        object->duration = request->duration;
    else
        object->duration = 100.0f;
    body = &object->body;
    memset_00125858(body, 0, sizeof(Body));
    slot = &D_0051E750[request->slot];
    func_00211BC0(request->slot);
    vu_copy(&slot->position, &request->position);
    body->joint = request->joint;
    body->slot = request->slot;
    body->unknown_48 = request->unknown_5A;
    body->unknown_4A = request->unknown_5C;
    body->flags = request->flags;
    object = func_00217720(side, request->kind);
    if (object == NULL)
        return;
    object->update = func_00214050;
    object->retire = func_00214AB0;
    body = &object->body;
    object->duration = request->duration;
    memset_00125858(body, 0, sizeof(Body));
    load_model(object, request);
    load_textures(body, request);
    if (object->model == NULL)
        return;
    if (request->flags & 0x40)
        func_0020F600(slot, request->actor->opponent, request->joint, slot->position.z);
    else
        func_0020F600(slot, request->actor, request->joint, slot->position.z);
    set_matrix(request->slot, slot);
    write_motion_matrix_from_quaternion(slot->matrix, request->rotation, slot);
    body->slot = request->slot;
    body->unknown_48 = request->unknown_5A;
    body->unknown_4A = request->unknown_5C;
    body->unknown_34 = request->unknown_70;
    body->unknown_44 = request->unknown_68;
}
