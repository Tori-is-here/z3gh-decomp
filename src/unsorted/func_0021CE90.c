#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Request {
    f32 *position;
    f32 *direction;
    s32 owner;
} Request;

typedef struct Message {
    u8 unknown_00[0x10];
    f32 position[4];
    u8 unknown_20[0x20];
    f32 rotation[4];
    s16 unknown_50;
    s16 operation;
    s16 unknown_54;
    s16 unknown_56;
    s16 unknown_58;
    u8 unknown_5A[0x12];
    s32 owner;
    u8 unknown_70[4];
    u32 flags;
    u8 unknown_78[0x14];
    s32 unknown_8C;
    s16 number;
    u8 unknown_92[2];
    s16 unknown_94;
    s16 unknown_96;
    s16 unknown_98;
    u8 unknown_9A[6];
    s16 unknown_A0;
    s16 unknown_A2;
    s16 unknown_A4;
    u8 unknown_A6[10];
} Message;

extern void *memset(void *, s32, u32);
extern f32 normalize_vector3_in_place(void *);
extern void build_half_angle_quaternion(f32 *, f32 *, f32 *);
extern s32 func_002119D0(void);
extern void prepare_shot_resource_message(Message *);
extern void dispatch_character_shot_resource_operation(s32, Message *);

/* Like func_0021CFB0, but the shot faces the other way and has another value in unknown_A2. */
void func_0021CE90(Request *request)
{
    f32 axis[4] = {0.0f, 1.0f, 0.0f, 1.0f};
    Message message;

    memset(&message, 0, sizeof(message));
    message.unknown_50 = 16;
    message.operation = 7;
    message.unknown_54 = 0;
    message.unknown_56 = 1;
    vu_copy(message.position, request->position);
    vu_negate(request->direction, request->direction);
    normalize_vector3_in_place(request->direction);
    build_half_angle_quaternion(message.rotation, axis, request->direction);
    message.unknown_58 = 0;
    message.unknown_8C = 2;
    message.unknown_94 = 6;
    message.unknown_96 = 6;
    message.unknown_98 = 6;
    message.unknown_A0 = 0;
    message.unknown_A2 = 4;
    message.unknown_A4 = 11;
    message.flags |= 0x10;
    message.number = func_002119D0();
    message.owner = request->owner;
    prepare_shot_resource_message(&message);
    dispatch_character_shot_resource_operation(message.operation, &message);
}
