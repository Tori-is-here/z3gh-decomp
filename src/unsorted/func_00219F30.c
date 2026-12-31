#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Actor {
    u8 unknown_000[0x650];
    f32 points[3][4];
} Actor;
typedef struct Character {
    u8 unknown_0000[0x1354];
    u8 *peer;
} Character;
typedef struct Side {
    u8 unknown_000[0xBB8];
    Character *character;
} Side;
typedef struct Render {
    u8 unknown_0000[0x8974];
    Actor *actors[2];
} Render;
typedef struct Hit {
    void *position;
    void *direction;
    s8 unknown_08[0x24];
} Hit;
typedef struct Arguments {
    f32 angle;
    s32 point;
    s32 index;
    s32 side;
} Arguments;
typedef struct Command {
    u8 unknown_00[0x2C];
    Arguments *arguments;
} Command;
extern Render *g_render_data_base;
extern void (*D_004212A8[])(Hit);
extern f32 normalize_vector3_in_place(void *);
extern f32 sinf(f32);
extern f32 cosf(f32);
extern void *memset(void *, s32, u32);

static inline void send_hit(Hit hit)
{
    D_004212A8[0](hit);
}

s32 func_00219F30(void *unused, Command *command)
{
    Arguments *arguments = command->arguments;
    f32 angle = arguments->angle;
    s32 point = arguments->point;
    s32 index = arguments->index;
    s32 side = arguments->side;
    Actor *actor = g_render_data_base->actors[side];
    Character *character;
    f32 (*points)[4];
    void *output;
    Hit hit;
    f32 position[4];
    f32 direction[4];

    actor += index;
    character = ((Side *)actor)->character;
    points = actor->points;
    output = position;
    vu_copy(output, points + point);
    vu_clear(direction);
    if (!(angle < 89.0f)) {
        direction[1] = -1.0f;
    } else if (angle <= -89.0f) {
        direction[1] = 1.0f;
    } else {
        angle = -(3.1415927f * angle / 180.0f);
        vu_subtract(direction, points[0], character->peer + 0x650);
        normalize_vector3_in_place(direction);
        direction[1] = sinf(angle) / cosf(angle);
        normalize_vector3_in_place(direction);
    }
    memset(&hit, 0, sizeof(hit));
    hit.position = position;
    hit.direction = direction;
    send_hit(hit);
    return 1;
}
