#include "m2c_prelude.h"

typedef struct Sprite {
    u8 unknown_00[0x18];
    s16 count;
    u8 unknown_1A[6];
    f32 x;
    f32 y;
    u8 unknown_28[8];
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Sprite;
typedef struct Cursor {
    u8 unknown_000[0x94];
    Sprite *sprite;
    u8 unknown_098[0x90];
    u16 letter;
} Cursor;
extern void append_render_queue_record(void *);

static inline f32 get_position(s16 index)
{
    return 5.0f + 30.0f * index;
}

void func_002FAED0(Cursor *cursor)
{
    Sprite *sprite = cursor->sprite;
    s32 letter = cursor->letter;
    f32 left;
    f32 right;
    f32 u0;
    f32 u1;
    f32 v0;
    f32 v1;
    s16 row;
    s16 column;

    if (letter != 0xFFFF) {
        if (letter & 0x100) {
            row = letter & 0xFF;
            u0 = 397.0f;
            u1 = 473.0f;
            v0 = get_position(row);
            v1 = 30.0f + v0;
            left = -38.0f;
            right = 38.0f;
        } else {
            row = letter / 13;
            column = letter % 13;
            u0 = get_position(column);
            v0 = get_position(row);
            u1 = 30.0f + u0;
            v1 = 30.0f + v0;
            left = -15.0f;
            right = 15.0f;
        }
        sprite->count = 1;
        sprite->x = 60.0f + (u0 + (u1 - u0) / 2.0f);
        sprite->y = 49.0f + (v0 + (v1 - v0) / 2.0f);
        sprite->top = -15.0f;
        sprite->bottom = 15.0f;
        sprite->left = left;
        sprite->right = right;
        sprite->v0 = v0;
        sprite->u0 = u0;
        sprite->u1 = u1;
        sprite->v1 = v1;
        append_render_queue_record(sprite);
    }
}
