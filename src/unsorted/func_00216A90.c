#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Owner {
    u8 unknown_0000[0x1350];
    s32 bank;
} Owner;

typedef struct Request {
    f32 position[4];
    u8 unknown_10[0x30];
    f32 rotation[4];
    s16 kind;
    u8 unknown_52[8];
    s16 unknown_5A;
    s16 unknown_5C;
    u8 unknown_5E[0xA];
    s32 unknown_68;
    Owner *owner;
    s32 unknown_70;
    s32 unknown_74;
    s32 unknown_78;
    u8 unknown_7C[8];
    f32 lifetime;
    f32 unknown_88;
    u8 unknown_8C[8];
    s16 kinds[3];
    u8 unknown_9A[6];
    s16 indices[3];
} Request;

typedef struct Body {
    f32 position[4];
    u8 unknown_10[0x10];
    s32 texture;
    s32 animation;
    s32 unknown_28;
    s32 unknown_2C;
    f32 unknown_30;
    s32 unknown_34;
    u8 unknown_38[4];
    s32 unknown_3C;
    u8 unknown_40[4];
    s16 unknown_44;
    s16 unknown_46;
    s16 unknown_48;
    s16 unknown_4A;
    u8 unknown_4C[4];
} Body;

typedef struct Effect {
    u8 unknown_00[8];
    void (*update)();
    void (*cleanup)();
    s32 record;
    u8 unknown_14[4];
    f32 lifetime;
    u8 unknown_1C[4];
    Body body;
} Effect;

extern Effect *func_00217720(s16, s16);
extern s32 func_0020D360(s32, s16, s16);
extern s32 func_0020D490(s32, s16, s16);
extern s32 func_0020D630(s32, s16, s16);
extern s32 create_ordered_resource_record_with_children(s32, s32, s32);
extern void *memset_00125858(void *, s32, u32);
extern void func_00214790();
extern void func_00214B00();
extern void func_0020C030(s32, f32 *, s32);

void func_00216A90(Request *request)
{
    Effect *effect = func_00217720(request->owner->bank, request->kind);
    Body *body;
    s32 bank;
    s16 kind;
    s32 resource;
    s32 flags;

    if (effect == 0)
        return;
    effect->update = func_00214790;
    effect->cleanup = func_00214B00;
    body = &effect->body;
    effect->lifetime = request->lifetime;
    memset_00125858(body, 0, sizeof(Body));
    kind = request->kind;
    bank = request->owner->bank;
    resource = func_0020D630(bank, request->kinds[1], request->indices[1]);
    if (resource != 0) {
        switch (kind) {
        case 1:
            if (bank)
                flags = 0x04000020;
            else
                flags = 0x04000010;
            break;

        case 2:
            if (bank)
                flags = 0x04000008;
            else
                flags = 0x04000004;
            break;

        case 4:
            if (bank)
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
            if (bank)
                flags = 0x04000100;
            else
                flags = 0x04000080;
            break;

        default:
            flags = 0;
            break;
        }
        effect->record = create_ordered_resource_record_with_children(resource, flags, 0);
    }
    bank = request->owner->bank;
    body->texture = func_0020D630(bank, request->kinds[0], request->indices[0]);
    body->unknown_28 = func_0020D360(bank, request->kinds[0], request->indices[0]);
    if (request->indices[2] > 0)
        body->animation = func_0020D490(bank, request->kinds[2], request->indices[2]);
    else
        body->animation = 0;
    if (effect->record != 0) {
        vu_copy(body->position, request->position);
        if (request->unknown_74 & 0x10)
            func_0020C030(effect->record, request->rotation, 0);
        body->unknown_3C = request->unknown_78;
        body->unknown_48 = request->unknown_5A;
        body->unknown_4A = request->unknown_5C;
        body->unknown_34 = request->unknown_70;
        body->unknown_44 = request->unknown_68;
        body->unknown_2C = request->unknown_74;
    }
}
