#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Shot {
    s8 count, resource, flags, component;
} Shot;

typedef struct Character {
    u8 unknown_0000[0xB9C];
    s32 form;
    u8 unknown_0BA0[0x115C];
    s32 condition;
} Character;

typedef struct Message {
    u8 unknown_00[0x10];
    f32 position[4];
    u8 unknown_20[0x30];
    s16 unknown_50;
    s16 operation;
    s16 unknown_54;
    u8 unknown_56[0x16];
    Character *character;
    u8 unknown_70[0x24];
    s16 unknown_94;
    s16 unknown_96;
    s16 unknown_98;
    u8 unknown_9A[6];
    s16 unknown_A0;
    s16 unknown_A2;
    s16 unknown_A4;
    u8 unknown_A6[10];
} Message;

typedef struct Request {
    f32 position[4];
    Character *character;
    s16 kind, component;
    u8 unknown_18[8];
} Request;

extern const Shot D_0040AB70[][3];
extern void func_00211A40(s32);
extern void *memset(void *, s32, u32);
extern void prepare_shot_resource_message(Message *);
extern void dispatch_character_shot_resource_operation(s32, Message *);
extern void func_00260790(Request *);

static inline const Shot *get_shot(Character *character, s32 variant)
{
    if (character->condition == 35)
        return &D_0040AB70[character->form][variant];
    return &D_0040AB70[character->condition][variant];
}

void func_0024A100(Character *character, s32 variant)
{
    const Shot *shot = get_shot(character, variant);
    Message message;

    func_00211A40(-1);
    memset(&message, 0, sizeof(message));
    message.unknown_50 = 0x400;
    message.position[0] = 1.0f;
    message.position[1] = -5000.0f;
    message.position[2] = 1.0f;
    message.position[3] = 1.0f;
    message.operation = 0;
    message.unknown_54 = 0;
    message.character = character;
    message.unknown_94 = 3;
    message.unknown_96 = 1;
    message.unknown_98 = 3;
    message.unknown_A0 = shot->count;
    message.unknown_A2 = shot->resource;
    message.unknown_A4 = shot->flags;
    prepare_shot_resource_message(&message);
    dispatch_character_shot_resource_operation(message.operation, &message);
    if (shot->component != -1) {
        Request request;

        memset(&request, 0, sizeof(request));
        vu_copy(request.position, message.position);
        request.character = character;
        request.kind = 1;
        request.component = shot->component;
        func_00260790(&request);
    }
}
